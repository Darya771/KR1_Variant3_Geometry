#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QLineF>
#include <QPainter>
#include <QPainterPath>

namespace {
constexpr int CenterX = 300;
constexpr int CenterY = 200;
constexpr int Radius = 120;

struct Scenario {
    QPointF start;
    QPointF goal;
    QVector<QPointF> points;
};

const Scenario Scenarios[] = {
    {{50, 350}, {550, 50}, {{50, 350}, {150, 150}, {185, 90}, {240, 58},
                            {325, 50}, {410, 66}, {550, 50}}},
    {{50, 50}, {550, 350}, {{50, 50}, {150, 250}, {185, 310}, {240, 342},
                            {325, 350}, {410, 334}, {550, 350}}},
    {{50, 45}, {550, 45}, {{50, 45}, {550, 45}}},
    {{300, 200}, {550, 50}, {}}
};

const QColor Ink("#2a3c4b");
const QColor RouteColor("#2058ab");
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_ui(std::make_unique<Ui::MainWindow>()),
      m_scene(new QGraphicsScene(0, 0, 600, 400, this))
{
    m_ui->setupUi(this);
    m_ui->graphicsView->setScene(m_scene);
    m_ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    m_scene->setBackgroundBrush(QColor("#f7f9fa"));

    const QPen gridPen(QColor("#e4e9ed"));
    for (int x = 25; x < 600; x += 25)
        m_scene->addLine(x, 0, x, 400, gridPen);
    for (int y = 25; y < 400; y += 25)
        m_scene->addLine(0, y, 600, y, gridPen);
    m_scene->addEllipse(CenterX - Radius, CenterY - Radius, 2 * Radius, 2 * Radius,
                        QPen(QColor("#aa8016"), 2), QBrush(QColor("#ffe6a0")));
    auto *caption = m_scene->addSimpleText(tr("Препятствие"));
    caption->setBrush(Ink);
    caption->setPos(CenterX - caption->boundingRect().width() / 2,
                    CenterY - caption->boundingRect().height() / 2);

    m_path = m_scene->addPath(QPainterPath(), QPen(RouteColor, 3, Qt::SolidLine, Qt::RoundCap,
                                                  Qt::RoundJoin));
    m_start = m_scene->addRect(-6, -6, 12, 12, QPen(Qt::white, 1), QBrush(QColor("#207344")));
    m_goal = m_scene->addRect(-6, -6, 12, 12, QPen(Qt::white, 1), QBrush(QColor("#b73939")));
    m_marker = m_scene->addEllipse(-4, -4, 8, 8, QPen(Qt::white, 1), QBrush(RouteColor));
    m_marker->setZValue(2);

    m_timer.setInterval(50);
    connect(&m_timer, &QTimer::timeout, this, &MainWindow::advanceMarker);
    connect(m_ui->scenarioBox, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &MainWindow::showScenario);
    connect(m_ui->btnRoute, &QPushButton::clicked, this, &MainWindow::showRoute);
    connect(m_ui->btnReset, &QPushButton::clicked, this, [this] {
        m_ui->scenarioBox->setCurrentIndex(0);
        showScenario(0);
    });

    showScenario(0);
    QTimer::singleShot(0, this, &MainWindow::fitScene);
}

MainWindow::~MainWindow() = default;

void MainWindow::showScenario(int index)
{
    const auto &scenario = Scenarios[index];
    m_points = scenario.points;
    m_start->setPos(scenario.start);
    m_goal->setPos(scenario.goal);
    m_ui->lineEditStartX->setText(QString::number(scenario.start.x()));
    m_ui->lineEditStartY->setText(QString::number(scenario.start.y()));
    m_ui->lineEditGoalX->setText(QString::number(scenario.goal.x()));
    m_ui->lineEditGoalY->setText(QString::number(scenario.goal.y()));
    m_ui->lineEditRadius->setText(QString::number(Radius));
    clearRoute();
}

void MainWindow::showRoute()
{
    clearRoute();
    if (m_points.isEmpty()) {
        m_ui->labelStatus->setText(tr("Сценарий без пути. Старт находится внутри круга."));
        return;
    }

    QPainterPath path;
    path.moveTo(m_points.first());
    double length = 0;
    for (int i = 1; i < m_points.size(); ++i) {
        path.lineTo(m_points.at(i));
        length += QLineF(m_points.at(i - 1), m_points.at(i)).length();
    }

    m_path->setPath(path);
    m_ui->labelLength->setText(tr("Длина пути: %1 ед. сцены").arg(length, 0, 'f', 1));
    m_ui->labelStatus->setText(tr("Показ пути"));
    m_marker->setPos(m_points.first());
    m_marker->show();
    m_timer.start();
}

void MainWindow::clearRoute()
{
    m_timer.stop();
    m_path->setPath(QPainterPath());
    m_marker->hide();
    m_segment = 0;
    m_travelled = 0;
    m_ui->labelLength->setText(tr("Длина пути: —"));
    m_ui->labelStatus->setText(tr("Нажмите «Показать маршрут»."));
}

void MainWindow::advanceMarker()
{
    constexpr double Step = 12;
    m_travelled += Step;
    while (m_segment + 1 < m_points.size()) {
        const QLineF segment(m_points.at(m_segment), m_points.at(m_segment + 1));
        const double length = segment.length();
        if (m_travelled < length) {
            m_marker->setPos(segment.pointAt(m_travelled / length));
            return;
        }
        m_travelled -= length;
        ++m_segment;
    }

    m_marker->setPos(m_points.last());
    m_marker->hide();
    m_timer.stop();
    m_ui->labelStatus->setText(tr("Точка достигла цели."));
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    QTimer::singleShot(0, this, &MainWindow::fitScene);
}

void MainWindow::fitScene()
{
    m_ui->graphicsView->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
}
