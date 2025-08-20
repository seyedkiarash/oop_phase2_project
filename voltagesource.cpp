// =======================================================================
// =======================================================================
//
//   FILE: src/View/voltagesource.cpp (New File)
//
// =======================================================================
// =======================================================================

#include "voltagesource.h"
#include <QPainter>

VoltageSourceView::VoltageSourceView(std::shared_ptr<Element> elementLogic, QGraphicsItem *parent)
    : CircuitComponent(elementLogic, parent)
{}

QRectF VoltageSourceView::boundingRect() const
{
    // این المان به صورت عمودی رسم می‌شود
    return QRectF(-15, -30, 30, 60);
}

void VoltageSourceView::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::white, 2));

    // رسم دایره
    painter->drawEllipse(QPointF(0, 0), 15, 15);

    // رسم علامت + و -
    painter->drawLine(-5, -7, 5, -7); // مثبت
    painter->drawLine(0, -12, 0, -2);
    painter->drawLine(-5, 7, 5, 7);   // منفی

    // رسم سیم‌های اتصال بالا و پایین
    painter->drawLine(0, -30, 0, -15);
    painter->drawLine(0, 15, 0, 30);

    painter->drawText(boundingRect().adjusted(5, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, QString::fromStdString(logicElement->name));
}

