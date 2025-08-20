//
// Created by Asus on 8/19/2025.
//
// =======================================================================
// =======================================================================
//
//   FILE: src/View/resistor.cpp (New File)
//
// =======================================================================
// =======================================================================

#include "resistor.h"
#include <QPainter>

ResistorView::ResistorView(std::shared_ptr<Element> elementLogic, QGraphicsItem *parent)
    : CircuitComponent(elementLogic, parent)
{}

QRectF ResistorView::boundingRect() const
{
    return QRectF(-30, -10, 60, 20);
}

void ResistorView::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(QPen(Qt::white, 2));

    // رسم مقاومت به صورت زیگزاگ
    QPainterPath path;
    path.moveTo(-25, 0);
    path.lineTo(-20, 0);
    path.lineTo(-15, -8);
    path.lineTo(-5, 8);
    path.lineTo(5, -8);
    path.lineTo(15, 8);
    path.lineTo(20, 0);
    path.lineTo(25, 0);
    painter->drawPath(path);

    painter->drawText(boundingRect(), Qt::AlignHCenter | Qt::AlignBottom, QString::fromStdString(logicElement->name));
}


// ... (فایل‌های capacitor.h/cpp, inductor.h/cpp, voltagesource.h/cpp به همین ترتیب اضافه می‌شوند) ...
// (برای اختصار، فقط Resistor به عنوان نمونه آورده شده است)

