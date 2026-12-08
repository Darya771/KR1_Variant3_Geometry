#pragma once

#include <QMainWindow>
#include <QPointF>
#include <QTimer>
#include <QVector>
#include <memory>

class QGraphicsScene;
class QGraphicsPathItem;
class QGraphicsRectItem;
class QGraphicsEllipseItem;
class QResizeEvent;

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void showScenario(int index);
    void showRoute();
    void clearRoute();
    void advanceMarker();
    void fitScene();

    std::unique_ptr<Ui::MainWindow> m_ui;
    QGraphicsScene *m_scene;
    QGraphicsPathItem *m_path;
    QGraphicsRectItem *m_start;
    QGraphicsRectItem *m_goal;
    QGraphicsEllipseItem *m_marker;
    QVector<QPointF> m_points;
    QTimer m_timer;
    int m_segment = 0;
    double m_travelled = 0;
};
