//
// Created by Asus on 8/19/2025.
//
// =======================================================================
// =======================================================================
//
//   FILE: src/View/graphicsview.cpp (New File, replaces schematicview.cpp)
//
// =======================================================================
// =======================================================================

#include "graphicsview.h"
#include "resistor.h" // برای ساخت نمونه‌های گرافیکی
// #include "capacitor.h" ...
#include <QPainter>

GraphicsView::GraphicsView(QWidget *parent) : QGraphicsView(parent)
{
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::RubberBandDrag);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

void GraphicsView::setModel(CircuitModel* model)
{
    circuitModel = model;
}

void GraphicsView::updateView()
{
    populateScene();
}

void GraphicsView::populateScene()
{
    scene->clear();
    if (!circuitModel) return;

    const auto& nodes = circuitModel->getProjectData().nodes;
    const auto& elements = circuitModel->getProjectData().elements;

    // ۱. رسم خطوط اتصال (سیم‌ها)
    for (const auto& element : elements) {
        if (element->node1 && element->node2) {
            QPen wirePen(Qt::gray, 2);
            scene->addLine(
                element->node1->getX(), element->node1->getY(),
                element->node2->getX(), element->node2->getY(),
                wirePen
            );
        }
    }

    // ۲. رسم المان‌ها
    for (const auto& element : elements) {
        CircuitComponent* graphicalItem = nullptr;
        std::string type = element->getType();

        if (type == "Resistor") {
            graphicalItem = new ResistorView(element);
        }
        // else if (type == "Capacitor") { ... }
        // ... (بقیه المان‌ها) ...

        if (graphicalItem) {
            scene->addItem(graphicalItem);
            graphicalItem->updateFromLogic();
        }
    }

    // ۳. رسم گره‌ها
    for (const auto& node : nodes) {
        scene->addEllipse(node->getX() - 3, node->getY() - 3, 6, 6, QPen(Qt::cyan), QBrush(Qt::cyan));
    }
}

void GraphicsView::drawBackground(QPainter *painter, const QRectF &rect)
{
    QGraphicsView::drawBackground(painter, rect);
    QPen pen(QColor(0x4A, 0x4A, 0x4A), 1, Qt::DotLine);
    painter->setPen(pen);
    int gridSize = 20;
    qreal left = int(rect.left()) - (int(rect.left()) % gridSize);
    qreal top = int(rect.top()) - (int(rect.top()) % gridSize);
    for (qreal x = left; x < rect.right(); x += gridSize)
        painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
    for (qreal y = top; y < rect.bottom(); y += gridSize)
        painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
}
