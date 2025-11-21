#pragma once
#include "glm/glm.hpp"
#include <QVector>

#define LowPrecision          0.005
#define HighPrecision         0.001
#define PI                    3.14159265358979323846
#define AngleToRadian         PI / 180.0
#define  RadianToAngle        180 / PI
namespace Arithmetric2D
{
	bool IsLocatedInRightArea(const glm::dvec2& S, const glm::dvec2& B, const glm::dvec2& T);
	bool CalculateConvexHull(QVector<glm::dvec2> Points, QVector<glm::dvec2>& ConvexHullPoints, QVector<glm::dvec2>& InsidePoints);

	// Intersect segment S(t) = sa + t(sb - sa), 0=< t <=1 against cylinder specified by p, q and r
	bool IntersectSegmentCylinder(const glm::dvec3& sa, const glm::dvec3& sb, const glm::dvec3& p, const glm::dvec3& q, float r, float& t);
	
};

