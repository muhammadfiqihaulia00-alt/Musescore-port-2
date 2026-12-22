#include "core/android_all.h"

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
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

#include <memory>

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
    explicit ScoreCanvas(QWidget *parent = nullptr)
        : QGraphicsView(parent), scene_(new QGraphicsScene(this))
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

    void setCore(Ms::MuseScoreCore *core) { core_ = core; }

    bool loadScore(const QString &path, QString *errorMessage = nullptr)
    {
        if (!core_) {
            if (errorMessage)
                *errorMessage = QStringLiteral("MuseScore core is not initialized.");
            return false;
        }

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

// Android's file picker returns a content:// URI that may not end in .mscz.
// MuseScore picks its reader from the file name, so copy the data into a
// private file whose extension matches the actual content.
static QString importScore(const QString &source, QString *error)
{
    QFile in(source);
    if (!in.open(QIODevice::ReadOnly)) {
        *error = QStringLiteral("Cannot read the file: %1").arg(in.errorString());
        return QString();
    }
    const QByteArray data = in.readAll();
    if (data.isEmpty()) {
        *error = QStringLiteral("The selected file returned no data.");
        return QString();
    }

    const QString dir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir().mkpath(dir);
    const bool zipped = data.startsWith("PK");
    const QString target = dir + (zipped ? QStringLiteral("/opened.mscz")
                                         : QStringLiteral("/opened.mscx"));
    QFile out(target);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)
        || out.write(data) != data.size()) {
        *error = QStringLiteral("Cannot copy the file: %1").arg(out.errorString());
        return QString();
    }
    return target;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MuseScore Android"));

    // Do not construct MuseScoreCore before the first Qt window is visible.
    std::unique_ptr<Ms::MuseScoreCore> core;

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("MuseScore Android"));
    window.resize(960, 640);

    auto *view = new ScoreCanvas(&window);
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

    // CI startup marker: Qt runtime started only after QApplication construction.
    window.statusBar()->showMessage(
        QStringLiteral("Qt window started. Tap Initialize MuseScore to load the notation engine."));

    QObject::connect(initializeAction, &QAction::triggered,
                     [&window, view, &core, initializeAction, openAction, zoomIn, zoomOut, fit]() {
        initializeAction->setEnabled(false);
        window.statusBar()->showMessage(QStringLiteral("Starting MuseScore 3.6.2 core..."));
        QApplication::processEvents();

        // This constructor was previously executed before window.show().
        // It is now deferred until the user explicitly requests initialization.
        if (!core) {
            core.reset(new Ms::MuseScoreCore);
            view->setCore(core.get());
        }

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
            QString());
        if (path.isEmpty())
            return;

        QString error;
        const QString localPath = importScore(path, &error);
        if (localPath.isEmpty() || !view->loadScore(localPath, &error)) {
            // Show what was actually picked so a failure can be diagnosed.
            QMessageBox::warning(&window, QStringLiteral("Open score"),
                QStringLiteral("%1\n\nSource: %2\nCopied bytes: %3")
                    .arg(error, path)
                    .arg(localPath.isEmpty() ? 0 : QFile(localPath).size()));
        } else {
            window.statusBar()->showMessage(QStringLiteral("Score opened."), 5000);
        }
    });

    QObject::connect(zoomIn, &QAction::triggered, [view]() { view->zoomBy(1.2); });
    QObject::connect(zoomOut, &QAction::triggered, [view]() { view->zoomBy(1.0 / 1.2); });
    QObject::connect(fit, &QAction::triggered, [view]() { view->fitScore(); });

    window.show();
    return app.exec();
}
