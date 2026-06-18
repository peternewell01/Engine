#include "Engine/Math/CubicBezierCurve2D.hpp"
#include "Engine/Math/SplineUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

CubicBezierCurve2D::CubicBezierCurve2D(Vec2 const& startPos, Vec2 const& guidePos1, Vec2 const& guidePos2, Vec2 const& endPos)
{
	m_startPos = startPos;
	m_guidePos1 = guidePos1;
	m_guidePos2 = guidePos2;
	m_endPos = endPos;
}

Vec2 CubicBezierCurve2D::EvaluateAtParametric(float parametricZeroToOne) const
{
	Vec2 finalPos;

	finalPos.x = ComputeCubicBezier1D(m_startPos.x, m_guidePos1.x, m_guidePos2.x, m_endPos.x, parametricZeroToOne);
	finalPos.y = ComputeCubicBezier1D(m_startPos.y, m_guidePos1.y, m_guidePos2.y, m_endPos.y, parametricZeroToOne);

	return finalPos;
}

float CubicBezierCurve2D::GetApproximateLength(int numSubdivisions) const
{
	float totalLength = 0.f;
	float distancePerDivision = 1.f / static_cast<float>(numSubdivisions);

	for (int divisionIndex = 0; divisionIndex < numSubdivisions; ++divisionIndex)
	{
		Vec2 lineStart = EvaluateAtParametric(distancePerDivision * divisionIndex);
		Vec2 lineEnd = EvaluateAtParametric(distancePerDivision * static_cast<float>(divisionIndex + 1));

		totalLength += (lineEnd - lineStart).GetLength();
	}
	return totalLength;
}

Vec2 CubicBezierCurve2D::EvaluateAtApproximateDistance(float distanceAlongCurve, int numSubdivisions)
{
	Vec2 finalPos; 

	float distancePerDivision = 1.f / static_cast<float>(numSubdivisions);
	
	for (int segmentIndex = 0; segmentIndex < numSubdivisions; ++segmentIndex)
	{
		Vec2 startPos = EvaluateAtParametric(distancePerDivision * segmentIndex);
		Vec2 endPos = EvaluateAtParametric(distancePerDivision * static_cast<float>(segmentIndex + 1));

		float distanceStartToEnd = GetDistance2D(startPos, endPos);

		if (distanceAlongCurve - distanceStartToEnd > 0.f)
		{
			distanceAlongCurve -= distanceStartToEnd;
		}
		else
		{
			float t = distanceAlongCurve / distanceStartToEnd;
			finalPos.x = Interpolate(startPos.x, endPos.x, t);
			finalPos.y = Interpolate(startPos.y, endPos.y, t);
			break;
		}
	}
	

	return finalPos;
}
