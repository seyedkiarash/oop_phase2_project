// =======================================================================
// =======================================================================
//
//   FILE: src/View/capacitor.cpp (New File)
//
// =======================================================================
// =======================================================================

#include "capacitor.h"
#include <QPainter>

CapacitorView::CapacitorView(std::shared_ptr<Element> elementLogic, QGraphicsItem *parent)
    : CircuitComponent(elementLogic, parent)
{}

QRectF CapacitorView::boundingRect() const
{
    return QRectF(-25, -15, 50, 30);
}

void CapacitorView::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::white, 2));

    // رسم سیم و صفحه سمت چپ
    painter->drawLine(-20, 0, -5, 0);
    painter->drawLine(-5, -10, -5, 10);

    // رسم سیم و صفحه سمت راست
    painter->drawLine(5, 0, 20, 0);
    painter->drawLine(5, -10, 5, 10);

    painter->drawText(boundingRect(), Qt::AlignHCenter | Qt::AlignBottom, QString::fromStdString(logicElement->name));
}