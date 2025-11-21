#include "View2D.h"
View2D::View2D(QWidget* parent)
	: QGraphicsView(parent)
{
	setContentsMargins(0, 0, 0, 0);
	setRenderHints(QPainter::HighQualityAntialiasing);
	int W = rect().width();
	int H = rect().height();
	m_scene = new Scene2D(this, W, H);
	m_scene->setSceneRect(-W * 0.5, -H * 0.5, W, H);
}

void View2D::wheelEvent(QWheelEvent* event)
{
	qDebug() << "wheelEvent";
}