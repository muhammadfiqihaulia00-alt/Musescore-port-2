#include "core/android_all.h"

#include <QAction>
#include <QApplication>
#include <QFileDialog>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QImage>
#include <QMainWindow>
#include <QMessageBox>
#include <QPainter>
#include <QStatusBar>
#include <QToolBar>
#include <QLabel>
#include <QtMath>

#include "mscore.h"
#include "musescoreCore.h"
#include "page.h"
#include "score.h"

namespace Ms {
QString mscoreGlobalShare = QStringLiteral(":/");
}

class ScoreCanvas final : public QGraphicsView
{
public:
    explicit ScoreCanvas(Ms::MuseScoreCore *core, QWidget *parent = nullptr)
        : QGraphicsView(parent), core_(core), scene_(new QGraphicsScene(this))
    {
        setScene(scene_);
        setRenderHint(QPainter::Antialiasing, true);
        setRenderHint(QPainter::TextAntialiasing, true);
        setDragMode(QGraphicsView::ScrollHandDrag);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setResizeAnchor(QGraphicsView::AnchorViewCenter);
        setBackgroundBrush(QColor("#d8dadd"));
        setMinimumSize(320, 240);
        setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    }

    bool loadScore(const QString &path, QString *errorMessage = nullptr)
    {
        auto *candidate = new Ms::MasterScore(Ms::MScore::defaultStyle());
        const Ms::Score::FileError result = candidate->loadMsc(path, false);
        if (result != Ms::Score::FileError::FILE_NO_ERROR) {
            delete candidate;
            if (errorMessage) {
                *errorMessage = QStringLiteral("MuseScore could not open this score (error %1).")
                    .arg(static_cast<int>(result));
            }
            return false;
        }

        core_->appendScore(candidate);
        core_->setCurrentScore(candidate);
        candidate->doLayout();
        if (candidate->pages().isEmpty()) {
            core_->scores().removeAll(candidate);
            core_->setCurrentScore(score_);
            delete candidate;
            if (errorMessage)
                *errorMessage = QStringLiteral("The score loaded, but MuseScore produced no pages.");
            return false;
        }

        if (score_) {
            core_->scores().removeAll(score_);
            delete score_;
        }
        score_ = candidate;
        renderPages();
        return true;
    }

    void zoomBy(qreal factor) { scale(factor, factor); }

    void fitScore()
    {
        if (!scene_->items().isEmpty())
            fitInView(scene_->sceneRect(), Qt::KeepAspectRatio);
    }

private:
    void renderPages()
    {
        scene_->clear();
        qreal y = 24.0;
        const qreal renderScale = 1.7;
        qreal maxWidth = 0.0;

        for (Ms::Page *page : score_->pages()) {
            const QRectF bounds = page->bbox();
            if (bounds.isEmpty())
                continue;

            const QSize imageSize(
                qMax(1, qCeil(bounds.width() * renderScale)),
                qMax(1, qCeil(bounds.height() * renderScale)));
            QImage image(imageSize, QImage::Format_ARGB32_Premultiplied);
            image.fill(Qt::white);

            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, true);
            painter.setRenderHint(QPainter::TextAntialiasing, true);
            painter.scale(renderScale, renderScale);
            painter.translate(-bounds.topLeft());
            page->draw(&painter);
            painter.end();

            QGraphicsPixmapItem *item = scene_->addPixmap(QPixmap::fromImage(image));
            item->setPos(24.0, y);
            y += image.height() + 28.0;
            maxWidth = qMax(maxWidth, static_cast<qreal>(image.width()));
        }

        scene_->setSceneRect(0.0, 0.0, maxWidth + 48.0, y + 24.0);
        fitScore();
    }

    Ms::MuseScoreCore *core_ = nullptr;
    QGraphicsScene *scene_ = nullptr;
    Ms::MasterScore *score_ = nullptr;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MuseScore Android"));

    // Constructing MuseScoreCore only registers the core instance. Heavy MuseScore
    // initialization is deliberately deferred until the user taps Initialize.
    Ms::MuseScoreCore core;

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("MuseScore Android"));
    window.resize(960, 640);

    auto *view = new ScoreCanvas(&core, &window);
    window.setCentralWidget(view);

    auto *toolbar = window.addToolBar(QStringLiteral("Score"));
    toolbar->setMovable(false);

    QAction *initializeAction = toolbar->addAction(QStringLiteral("Initialize MuseScore"));
    QAction *openAction = toolbar->addAction(QStringLiteral("Open"));
    QAction *zoomIn = toolbar->addAction(QStringLiteral("Zoom +"));
    QAction *zoomOut = toolbar->addAction(QStringLiteral("Zoom −"));
    QAction *fit = toolbar->addAction(QStringLiteral("Fit"));
    openAction->setEnabled(false);
    zoomIn->setEnabled(false);
    zoomOut->setEnabled(false);
    fit->setEnabled(false);

    window.statusBar()->showMessage(
        QStringLiteral("Qt runtime started. Tap Initialize MuseScore to start the notation engine."));

    QObject::connect(initializeAction, &QAction::triggered,
                     [&window, view, initializeAction, openAction, zoomIn, zoomOut, fit]() {
        initializeAction->setEnabled(false);
        window.statusBar()->showMessage(QStringLiteral("Initializing MuseScore 3.6.2..."));
        QApplication::processEvents();

        Ms::MScore::init();
        Ms::MScore::pixelRatio = 1.0;
        Ms::MScore::readDefaultStyle(QStringLiteral(":/styles/Leland.mss"));

        QString error;
        if (!view->loadScore(QStringLiteral(":/data/std_sample.mscx"), &error)) {
            QMessageBox::warning(&window, QStringLiteral("MuseScore core"), error);
            initializeAction->setEnabled(true);
            return;
        }

        openAction->setEnabled(true);
        zoomIn->setEnabled(true);
        zoomOut->setEnabled(true);
        fit->setEnabled(true);
        window.statusBar()->showMessage(
            QStringLiteral("MuseScore 3.6.2 notation engine initialized successfully."));
        view->fitScore();
    });

    QObject::connect(openAction, &QAction::triggered, [&window, view]() {
        const QString path = QFileDialog::getOpenFileName(
            &window,
            QStringLiteral("Open MuseScore file"),
            QString(),
            QStringLiteral("MuseScore files (*.mscx *.mscz)"));
        if (path.isEmpty())
            return;

        QString error;
        if (!view->loadScore(path, &error))
            QMessageBox::warning(&window, QStringLiteral("Open score"), error);
        else
            window.statusBar()->showMessage(path, 5000);
    });

    QObject::connect(zoomIn, &QAction::triggered, [view]() { view->zoomBy(1.2); });
    QObject::connect(zoomOut, &QAction::triggered, [view]() { view->zoomBy(1.0 / 1.2); });
    QObject::connect(fit, &QAction::triggered, [view]() { view->fitScore(); });

    window.show();
    return app.exec();
}
