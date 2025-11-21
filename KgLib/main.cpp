#include "KgLib.h"
#include <QtWidgets/QApplication>
#include "glm/glm.hpp"
#include "Algorithm/Arithmetric2D.h"
#include "Algorithm/TreeStructure.h"
#include <qDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    KgLib w;
    w.show();

	//glm::dvec3 sa(0, 50, 20);
	//glm::dvec3 sb(0, -50, 20);
	//glm::dvec3 p(0, 0, 0);
	//glm::dvec3 q(0, 100, 0);
	//float r = 50;
	//float t = 0.0;
	//bool res = Arithmetric2D::IntersectSegmentCylinder(sa, sb, p, q, r, t);
	//if (res)
	//	qDebug() << "intersect!" << " t -" << t;
	//else
	//	qDebug() << "non";

	TreeTest::Test_BindTreeHeight();
    return a.exec();
}
