#include "Arithmetric2D.h"

bool Arithmetric2D::IsLocatedInRightArea(const glm::dvec2& A, const glm::dvec2& B, const glm::dvec2& T)
{
	glm::dvec2 AT = T - A;
	glm::dvec2 AB = B - A;
	if (fabs(AT.x * AB.y - AT.y * AB.x) < LowPrecision)
		return true;

	if (AT.x * AB.y - AT.y * AB.x > LowPrecision)
		return true;

	return false;
}

bool Arithmetric2D::CalculateConvexHull(QVector<glm::dvec2> Points, QVector<glm::dvec2>& ConvexHullPoints, QVector<glm::dvec2>& InsidePoints)
{
	if (Points.size() < 3)
		return false;

	QVector<std::pair<glm::dvec2, glm::dvec2>> ConvexHullEdges;

	for (int i = 0; i < Points.size(); ++i)
	{
		glm::dvec2 p1 = Points[i];
		for (int j = i + 1; j < Points.size(); ++j)
		{
			if (j == 3)
				;
			glm::dvec2 p2 = Points[j];
			bool isFirst = true;
			bool isSide;
			bool isLeagal = false;
			for (int k = 0; k < Points.size(); ++k)
			{
				if (k == i || k == j)
					continue;
			
				glm::dvec2 testP = Points[k];
				bool newTestFlag = IsLocatedInRightArea(p1, p2, testP);
				if (isFirst) {
					isSide = newTestFlag;
					isFirst = false;
					isLeagal = true;
				}
				else if (isSide != newTestFlag)
				{
					isSide = newTestFlag;
					isLeagal = false;
					break;
				}
			}

			if (isLeagal)
			{
				ConvexHullEdges.push_back(std::make_pair(p1, p2));
				
			}
		}
	}

	if (ConvexHullEdges.isEmpty())
		return false;
	ConvexHullPoints.push_back(ConvexHullEdges[0].first);
	ConvexHullPoints.push_back(ConvexHullEdges[0].second);
	glm::dvec2 searchEnd = ConvexHullEdges[0].second;
	
	for (int i = 1; i < ConvexHullEdges.size(); ++i)
	{
		if (ConvexHullEdges[i].first == searchEnd)
		{
			searchEnd = ConvexHullEdges[i].second;
			ConvexHullPoints.push_back(ConvexHullEdges[i].second);
		}
		else if (ConvexHullEdges[i].second == searchEnd)
		{
			searchEnd = ConvexHullEdges[i].first;
			ConvexHullPoints.push_back(ConvexHullEdges[i].first);
		}
	}

	for (int i = 0; i < Points.size(); ++i)
	{
		bool isConvexEdgePoint = false;
		for (int j = 0; j < ConvexHullPoints.size(); ++j)
		{
			if (Points[i] == ConvexHullPoints[j])
			{
				isConvexEdgePoint = true;
				break;
			}
		}
		if (!isConvexEdgePoint)
			InsidePoints.push_back(Points[i]);
	}
}

// Intersect segment S(t) = sa + t(sb - sa), 0=< t <=1 against cylinder specified by p, q and r
bool Arithmetric2D::IntersectSegmentCylinder(const glm::dvec3& sa, const glm::dvec3& sb, const glm::dvec3& p, const glm::dvec3& q, float r, float& t)
{
	glm::dvec3 d = q - p;
	glm::dvec3 m = sa - p;
	glm::dvec3 n = sb - sa;

	float md = glm::dot(m, d);
	float nd = glm::dot(n, d);
	float dd = glm::dot(d, d);

	// Test if segment fully outside either endcap of cylinder
	if (md < 0.0f && md + nd < 0.0f) return false; // Segment outside ‘p’ side of cylinder
	if (md > dd && md + nd > dd) return false; // Segment outside 'q' side of cylinder
	float nn = glm::dot(n, n);
	float mn = glm::dot(m, n);
	float a = dd * nn - nd * nd;
	float k = glm::dot(m, m) - r * r;
	float c = dd * k - md * md;

	if (fabs(a) < HighPrecision)  // 感觉这里不够严谨
	{// Segment runs parallel to cylinder axis
		if (c > 0.0f) return false; // ‘a' and thus the segment lie outside cylinder

		 // Now konwn that segment intersect cylinder, figure out how it intersects.
		if (md < 0.0f) t = -mn / nn;
		else if (md > dd) t = (nd - mn) / nn; // Intersect segment against ’q‘ end cap
		else
			t = 0.0f;
		return true;
	}

	float b = dd * mn - nd * md;
	float discar = b * b - a * c;
	if (discar < 0.0)
		return false;    // No real roots, no intersection
	t = (-b - std::sqrt(discar)) / a;

	if (t < 0.0f || t > 1.0f) return false; // Intersection lines outside segment.
	if (md + t * nd < 0.0f)
	{ // Intersection outside cylinder on p side.
		if (nd <= 0.0f) return 0; // Segment pointint away from endcap
		t = -md / nd;
		// Keep intersection if Dot(s(t) - q, s(t) - q) < r^2
		return k + 2 * t * (mn + t * nn) < 0.0f;

	}
	else if (md + t * nd > dd) {
		// Intersection outside cylinder on q side
		if (nd > 0.0f) return false; // Segment point away from endcap
		t = (dd - md) / nd;
		// keep intersection if Dot(S(t) - q,S(t) - q) <= r ^ 2
		return k + dd - 2 * md + t * (2 * (mn - nd) + t * nn) < 0.0f;
	}

}