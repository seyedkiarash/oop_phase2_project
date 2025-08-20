// =======================================================================
// =======================================================================
//
//   FILE: src/View/graphicsview.h (New File, replaces schematicview.h)
//
// =======================================================================
// =======================================================================

#ifndef GRAPHICSVIEW_H
#define GRAPHICSVIEW_H

#include <QGraphicsView>
#include "circuitmodel.h"

class GraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit GraphicsView(QWidget *parent = nullptr);
    void setModel(CircuitModel* model);

    public slots:
        void updateView();

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    void populateScene();

    QGraphicsScene *scene;
    CircuitModel* circuitModel = nullptr;
};

#endif // GRAPHICSVIEW_H

