#include "KgLib.h"
#include "View2D\View2D.h"
#include "Algorithm\Arithmetric2D.h"
#include  <QTimer>

KgLib::KgLib(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
	View2D* viewer = new View2D(ui.centralWidget);
	//QGraphicsLineItem* line = new QGraphicsLineItem(0, 0, 100, 100);
	//viewer->m_scene->addItem(line);
	viewer->show();
	
	QTimer timer;
	timer.singleShot(100, [=]() {
		viewer->resize(ui.centralWidget->size());
	});

	
	QVector<glm::dvec2> points;
	// 1. 明显的凸包点（应该在凸包上）
	points.append(glm::dvec2(0.0, 0.0));    // 左下
	points.append(glm::dvec2(100.0, 0.0));   // 右下
	
	// 2. 内部点（不应该在凸包上）
	points.append(glm::dvec2(50.0, 50.0));    // 中心
	points.append(glm::dvec2(20.0, 30.0));    // 内部
	points.append(glm::dvec2(70.0, 20.0));    // 内部
	points.append(glm::dvec2(30.0, 70.0));    // 内部

		// 4. 一些随机点
	points.append(glm::dvec2(10.0, 10.0));
	points.append(glm::dvec2(90.0, 10.0));
	points.append(glm::dvec2(90.0, 90.0));
	points.append(glm::dvec2(10.0, 90.0));

	// 5. 共线点（测试算法对共线的处理）
	


	//points.append(glm::dvec2(100.0, 100.0));  // 右上
	//points.append(glm::dvec2(0.0, 100.0));   // 左上


	QVector<glm::dvec2> convexHullPoints, insidePoints;
	Arithmetric2D::CalculateConvexHull(points, convexHullPoints, insidePoints);
	qDebug() << "convexHullPoints  size:" << convexHullPoints.size();
	
	QPainterPath path;
	for (int i = 0; i < convexHullPoints.size(); ++i)
	{
		if (i == 0)
			path.moveTo(QPointF(convexHullPoints[i].x, convexHullPoints[i].y));
		else
			path.lineTo(QPointF(convexHullPoints[i].x, convexHullPoints[i].y));

		if (i == convexHullPoints.size()-1)
			path.lineTo(QPointF(convexHullPoints[0].x, convexHullPoints[0].y));
	}
	QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
	viewer->m_scene->addItem(pathItem);

	double pointsSize = 2;
	for (int i = 0; i < points.size(); ++i)
	{
		QGraphicsEllipseItem* item = new QGraphicsEllipseItem(-pointsSize / 2, -pointsSize / 2, pointsSize, pointsSize);
		item->setPos(points[i].x, points[i].y);
		viewer->m_scene->addItem(item);
	}
}

KgLib::~KgLib()
{}
