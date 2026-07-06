#pragma once

#include "alchemist/GameController.hpp"

#include <QWidget>

class AlchemyMapWidget : public QWidget
{
public:
    explicit AlchemyMapWidget(QWidget *parent = nullptr);

    void setGame(const alchemist::GameController *game);
    void setPreview(const alchemist::PathPreview &preview);
    void clearPreview();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPointF toCanvas(alchemist::Vec2 value) const;
    void drawPath(QPainter &painter, const std::vector<alchemist::Vec2> &path, const QPen &pen) const;
    void drawPathFrom(QPainter &painter, alchemist::Vec2 start, const std::vector<alchemist::Vec2> &path, const QPen &pen) const;
    void drawLegend(QPainter &painter) const;

    const alchemist::GameController *game_ = nullptr;
    alchemist::PathPreview preview_;
    bool hasPreview_ = false;
};
