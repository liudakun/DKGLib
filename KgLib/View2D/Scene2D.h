#pragma once
#include <QGraphicsScene>
#include <QDebug>
class Scene2D : public QGraphicsScene
{
	Q_OBJECT
public:
	Scene2D(QObject* parent, size_t W, size_t H);
protected:

};

