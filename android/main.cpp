#include <QAction>
#include <QBrush>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QMainWindow>
#include <QPainter>
#include <QPen>
#include <QToolBar>
#include <QApplication>

class ScorePreview final : public QGraphicsView
{
public:
    explicit ScorePreview(QWidget *parent = nullptr)
        : QGraphicsView(parent), scene_(new QGraphicsScene(this))
    {
        setScene(scene_);
        setRenderHint(QPainter::Antialiasing, true);
        setDragMode(QGraphicsView::ScrollHandDrag);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setResizeAnchor(QGraphicsView::AnchorViewCenter);
        setBackgroundBrush(QColor("#fafafa"));
        setMinimumSize(320, 240);
        drawStarterScore();
    }

    void zoomBy(qreal factor)
    {
        scale(factor, factor);
    }

private:
    void drawStarterScore()
    {
        scene_->setSceneRect(0, 0, 920, 560);

        auto *heading = scene_->addText(
            QStringLiteral("MuseScore Android — porting preview"));
        heading->setDefaultTextColor(QColor("#202124"));
        heading->setPos(36, 24);
        QFont headingFont = heading->font();
        headingFont.setPointSize(18);
        headingFont.setBold(true);
        heading->setFont(headingFont);

        auto *hint = scene_->addText(
            QStringLiteral("The notation engine is not connected yet. This is the Android UI shell."));
        hint->setDefaultTextColor(QColor("#5f6368"));
        hint->setPos(38, 62);

        const qreal left = 70;
        const qreal right = 850;
        const qreal top = 190;
        const qreal spacing = 16;
        QPen staffPen(QColor("#30343b"));
        staffPen.setWidthF(1.4);

        for (int line = 0; line < 5; ++line) {
            const qreal y = top + line * spacing;
            scene_->addLine(left, y, right, y, staffPen);
        }

        scene_->addLine(left, top - 8, left, top + 4 * spacing + 8, staffPen);
        scene_->addLine(340, top - 8, 340, top + 4 * spacing + 8, staffPen);
        scene_->addLine(right, top - 8, right, top + 4 * spacing + 8, staffPen);

        const qreal noteX[] = {150, 205, 260, 390, 445, 500, 555, 650, 705, 760};
        const int noteStep[] = {4, 3, 2, 1, 0, 2, 4, 3, 1, 0};
        QPen notePen(QColor("#202124"));
        QBrush noteBrush(QColor("#202124"));

        for (int i = 0; i < 10; ++i) {
            const qreal x = noteX[i];
            const qreal y = top + 4 * spacing - noteStep[i] * (spacing / 2.0);
            auto *head = scene_->addEllipse(x, y - 5, 17, 11, notePen, noteBrush);
            head->setRotation(-18);
            scene_->addLine(x + 14, y, x + 14, y - 48, notePen);
        }

        auto *footer = scene_->addText(
            QStringLiteral("Next: connect MuseScore 3.6.2 score loading and rendering."));
        footer->setDefaultTextColor(QColor("#5f6368"));
        footer->setPos(38, 330);
    }

    QGraphicsScene *scene_;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("MuseScore Android"));
    window.resize(960, 640);

    auto *view = new ScorePreview(&window);
    window.setCentralWidget(view);

    auto *toolbar = window.addToolBar(QStringLiteral("View"));
    toolbar->setMovable(false);

    QAction *zoomIn = toolbar->addAction(QStringLiteral("Zoom +"));
    QAction *zoomOut = toolbar->addAction(QStringLiteral("Zoom −"));
    QAction *fit = toolbar->addAction(QStringLiteral("Fit"));

    QObject::connect(zoomIn, &QAction::triggered, [&view]() {
        view->zoomBy(1.2);
    });
    QObject::connect(zoomOut, &QAction::triggered, [&view]() {
        view->zoomBy(1.0 / 1.2);
    });
    QObject::connect(fit, &QAction::triggered, [&view]() {
        view->fitInView(view->sceneRect(), Qt::KeepAspectRatio);
    });

    window.show();
    return app.exec();
}
