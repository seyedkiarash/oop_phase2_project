// =======================================================================
// =======================================================================
//
//   FILE: src/View/inductor.cpp (New File)
//
// =======================================================================
// =======================================================================

#include "inductor.h"
#include <QPainter>

InductorView::InductorView(std::shared_ptr<Element> elementLogic, QGraphicsItem *parent)
    : CircuitComponent(elementLogic, parent)
{}

QRectF InductorView::boundingRect() const
{
    return QRectF(-25, -15, 50, 30);
}

void InductorView::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::white, 2));

    // رسم سلف به صورت سیم‌پیچ
    painter->drawLine(-20, 0, -15, 0);
    painter->drawArc(QRectF(-15, -5, 10, 10), 180 * 16, -180 * 16);
    painter->drawArc(QRectF(-5, -5, 10, 10), 180 * 16, -180 * 16);
    painter->drawArc(QRectF(5, -5, 10, 10), 180 * 16, -180 * 16);
    painter->drawLine(15, 0, 20, 0);

    painter->drawText(boundingRect(), Qt::AlignHCenter | Qt::AlignBottom, QString::fromStdString(logicElement->name));
}