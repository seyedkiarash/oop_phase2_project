// =======================================================================
// =======================================================================
//
//   FILE: src/View/wire.h (New File)
//
// =======================================================================
// =======================================================================

#ifndef WIRE_H
#define WIRE_H

#include <QGraphicsLineItem>

class CircuitComponent; // Forward declaration

// توجه: این کلاس مستقیماً از QGraphicsLineItem ارث‌بری می‌کند
// چون یک المان ساده نیست و منطق اتصال دارد
class Wire : public QGraphicsLineItem
{
public:
    Wire(QGraphicsItem *parent = nullptr);
    // ... (در آینده متدهای بیشتری برای مدیریت اتصال اضافه خواهد شد)
};

#endif // WIRE_H

