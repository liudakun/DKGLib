#include "Scene2D.h"
#include <QGraphicsView>

Scene2D::Scene2D(QObject* parent, size_t W, size_t H)
	: QGraphicsScene(parent)
{
	setItemIndexMethod(QGraphicsScene::NoIndex);
	
	static_cast<QGraphicsView*>(parent)->setScene(this);
	setSceneRect(-W * 0.5, -H * 0.5, W, H);
	update();
}