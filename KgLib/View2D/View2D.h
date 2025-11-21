#pragma once
#include<QGraphicsView>
#include <QGraphicsLineItem>
#include <QGraphicsPathItem>
#include <QGraphicsEllipseItem>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include "Scene2D.h"

class View2D : public QGraphicsView
{
	Q_OBJECT
public:
	View2D(QWidget* parent);
protected:
	void wheelEvent(QWheelEvent* event) override;
public:
	Scene2D* m_scene = NULL;
};

