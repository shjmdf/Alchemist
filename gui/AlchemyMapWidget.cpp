#include "AlchemyMapWidget.hpp"

#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QPolygonF>
#include <QSizePolicy>
#include <QString>
#include <algorithm>

AlchemyMapWidget::AlchemyMapWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(520, 520);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void AlchemyMapWidget::setGame(const alchemist::GameController *game)
{
    game_ = game;
    update();
}

void AlchemyMapWidget::setPreview(const alchemist::PathPreview &preview)
{
    preview_ = preview;
    hasPreview_ = true;
    update();
}

void AlchemyMapWidget::clearPreview()
{
    preview_ = {};
    hasPreview_ = false;
    update();
}

void AlchemyMapWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(248, 244, 234));

    const int side = std::min(width(), height());
    const QPointF center(width() / 2.0, height() / 2.0);
    const double radius = side * 0.43;

    painter.setPen(QPen(QColor(112, 92, 68), 2));
    painter.setBrush(QColor(252, 249, 242));
    painter.drawEllipse(center, radius, radius);

    painter.setPen(QPen(QColor(188, 173, 150), 1));
    painter.drawLine(toCanvas({-130.0, 0.0}), toCanvas({130.0, 0.0}));
    painter.drawLine(toCanvas({0.0, -130.0}), toCanvas({0.0, 130.0}));

    painter.setPen(QColor(85, 72, 58));
    painter.setFont(QFont("Helvetica", 10, QFont::DemiBold));
    painter.drawText(toCanvas({0.0, -132.0}) + QPointF(-18.0, -8.0), "Blood");
    painter.drawText(toCanvas({106.0, 0.0}) + QPointF(8.0, 4.0), "Yellow");
    painter.drawText(toCanvas({0.0, 132.0}) + QPointF(-22.0, 20.0), "Phlegm");
    painter.drawText(toCanvas({-130.0, 0.0}) + QPointF(-52.0, 4.0), "Black");

    if (game_ == nullptr)
    {
        return;
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(122, 174, 122, 48));
    for (const alchemist::Vec2 &explored : game_->map().explorationCenters())
    {
        painter.drawEllipse(toCanvas(explored), radius * 42.0 / 140.0, radius * 42.0 / 140.0);
    }

    painter.setFont(QFont("Helvetica", 8, QFont::DemiBold));
    for (const alchemist::PotionNode &node : game_->map().potionNodes())
    {
        const QPointF point = toCanvas(node.position);
        if (node.special)
        {
            QPolygonF diamond;
            diamond << point + QPointF(0.0, -9.0)
                    << point + QPointF(9.0, 0.0)
                    << point + QPointF(0.0, 9.0)
                    << point + QPointF(-9.0, 0.0);
            painter.setPen(QPen(QColor(144, 100, 28), 1.5));
            painter.setBrush(QColor(240, 191, 83, 170));
            painter.drawPolygon(diamond);
        }
        else
        {
            painter.setPen(QPen(QColor(111, 100, 84), 1.3));
            painter.setBrush(QColor(231, 221, 203, 170));
            painter.drawEllipse(point, node.radius * 0.45, node.radius * 0.45);
        }

        const QString label = QString::fromStdString(node.name).left(2);
        painter.setPen(QColor(84, 68, 48));
        painter.drawText(point + QPointF(8.0, -8.0), label);
    }

    for (const alchemist::Portal &portal : game_->map().portals())
    {
        painter.setPen(QPen(portal.activated ? QColor(71, 111, 176) : QColor(150, 139, 126), 2));
        painter.setBrush(portal.activated ? QColor(132, 170, 232) : QColor(224, 216, 203));
        painter.drawEllipse(toCanvas(portal.entrance), 7.0, 7.0);
        painter.setBrush(portal.activated ? QColor(87, 137, 207) : QColor(196, 188, 176));
        painter.drawRect(QRectF(toCanvas(portal.exit) - QPointF(5.0, 5.0), QSizeF(10.0, 10.0)));
    }

    if (game_->activeOrder())
    {
        painter.setPen(QPen(QColor(201, 90, 68), 2));
        painter.setBrush(QColor(248, 142, 118, 80));
        painter.drawEllipse(toCanvas(game_->activeOrder()->targetPosition), 12.0, 12.0);
    }

    drawPath(painter, game_->potion().historyPath, QPen(QColor(60, 102, 156), 3));
    drawPathFrom(painter, game_->potion().currentPosition, game_->potion().pendingPath, QPen(QColor(213, 146, 53), 2, Qt::DashLine));

    if (game_->potion().pendingHeatRadius > 0.0 && !game_->potion().pendingPath.empty())
    {
        const double heatPixels = radius * game_->potion().pendingHeatRadius / 140.0;
        painter.setPen(QPen(QColor(218, 96, 72, 130), 1.5, Qt::DashLine));
        painter.setBrush(QColor(218, 96, 72, 28));
        painter.drawEllipse(toCanvas(game_->potion().pendingPath.back()), heatPixels, heatPixels);
    }

    if (hasPreview_)
    {
        if (preview_.heatRadius > 0.0)
        {
            const double heatPixels = radius * preview_.heatRadius / 140.0;
            painter.setPen(QPen(QColor(218, 96, 72, 150), 1.7, Qt::DashLine));
            painter.setBrush(QColor(218, 96, 72, 34));
            painter.drawEllipse(toCanvas(preview_.heatCenter), heatPixels, heatPixels);
        }
        drawPathFrom(painter, game_->potion().currentPosition, preview_.fullPath, QPen(QColor(120, 120, 120), 1, Qt::DotLine));
        drawPathFrom(painter, game_->potion().currentPosition, preview_.actualPath, QPen(QColor(97, 150, 91), 2, Qt::DashLine));
    }

    painter.setPen(QPen(QColor(36, 40, 45), 2));
    painter.setBrush(QColor(41, 48, 58));
    painter.drawEllipse(toCanvas(game_->potion().currentPosition), 6.5, 6.5);
    drawLegend(painter);
}

QPointF AlchemyMapWidget::toCanvas(alchemist::Vec2 value) const
{
    const int side = std::min(width(), height());
    const double scale = side * 0.43 / 140.0;
    return QPointF(width() / 2.0 + value.x * scale, height() / 2.0 + value.y * scale);
}

void AlchemyMapWidget::drawPath(QPainter &painter, const std::vector<alchemist::Vec2> &path, const QPen &pen) const
{
    if (path.size() < 2)
    {
        return;
    }

    QPainterPath painterPath;
    painterPath.moveTo(toCanvas(path.front()));
    for (std::size_t i = 1; i < path.size(); ++i)
    {
        painterPath.lineTo(toCanvas(path[i]));
    }

    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(painterPath);
}

void AlchemyMapWidget::drawPathFrom(QPainter &painter, alchemist::Vec2 start, const std::vector<alchemist::Vec2> &path, const QPen &pen) const
{
    if (path.empty())
    {
        return;
    }

    QPainterPath painterPath;
    painterPath.moveTo(toCanvas(start));
    for (const alchemist::Vec2 &point : path)
    {
        painterPath.lineTo(toCanvas(point));
    }

    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(painterPath);
}

void AlchemyMapWidget::drawLegend(QPainter &painter) const
{
    const QRectF box(14.0, 14.0, 164.0, 112.0);
    painter.setPen(QPen(QColor(171, 160, 142), 1));
    painter.setBrush(QColor(255, 252, 245, 218));
    painter.drawRoundedRect(box, 6.0, 6.0);

    painter.setFont(QFont("Helvetica", 8));
    painter.setPen(QColor(74, 64, 52));
    painter.drawText(QPointF(26.0, 33.0), "Legend");

    painter.setPen(QPen(QColor(111, 100, 84), 1.2));
    painter.setBrush(QColor(231, 221, 203, 170));
    painter.drawEllipse(QPointF(30.0, 50.0), 5.0, 5.0);
    painter.setPen(QColor(74, 64, 52));
    painter.drawText(QPointF(44.0, 54.0), "Potion node");

    QPolygonF diamond;
    diamond << QPointF(30.0, 64.0) << QPointF(36.0, 70.0) << QPointF(30.0, 76.0) << QPointF(24.0, 70.0);
    painter.setPen(QPen(QColor(144, 100, 28), 1.2));
    painter.setBrush(QColor(240, 191, 83, 170));
    painter.drawPolygon(diamond);
    painter.setPen(QColor(74, 64, 52));
    painter.drawText(QPointF(44.0, 74.0), "Special node");

    painter.setPen(QPen(QColor(150, 139, 126), 1.2));
    painter.setBrush(QColor(224, 216, 203));
    painter.drawEllipse(QPointF(30.0, 90.0), 5.0, 5.0);
    painter.drawRect(QRectF(25.0, 101.0, 10.0, 10.0));
    painter.setPen(QColor(74, 64, 52));
    painter.drawText(QPointF(44.0, 94.0), "Portal entrance");
    painter.drawText(QPointF(44.0, 114.0), "Portal exit");
}
