#include "Engine/Math/CubicHermiteCurve2D.hpp"
#include "Engine/Math/MathUtils.hpp"


CubicHermiteCurve::CubicHermiteCurve(Vec2 const& startPos, Vec2 const& startVel, Vec2 const& endPos, Vec2 const& endVel)
{
	m_startPos = startPos;
	m_endPos = endPos;
	m_startVel = startVel;
	m_endVel = endVel;
}

CubicHermiteCurve::CubicHermiteCurve(CubicBezierCurve2D const& bezierCurve)
{
	m_startPos = bezierCurve.m_startPos;
	m_endPos = bezierCurve.m_endPos;

	m_startVel = 3.f * (bezierCurve.m_guidePos1 - bezierCurve.m_startPos);
	m_endVel = 3.f * (bezierCurve.m_endPos - bezierCurve.m_guidePos2);
}

Vec2 CubicHermiteCurve::EvaluateAtParametric(float parametricZeroToOne) const
{
	Vec2 guidePos1 = m_startPos + (m_startVel * .3333333f);
	Vec2 guidePos2 = m_endPos - (m_endVel * .3333333f);

	CubicBezierCurve2D bezierVersion = CubicBezierCurve2D(m_startPos, guidePos1, guidePos2, m_endPos);



	return bezierVersion.EvaluateAtParametric(parametricZeroToOne);
}

float CubicHermiteCurve::GetApproximateLength(int numSubdivisions) const
{
	Vec2 guidePos1 = m_startPos + (m_startVel * .3333333f);
	Vec2 guidePos2 = m_endPos - (m_endVel * .3333333f);

	CubicBezierCurve2D bezierVersion = CubicBezierCurve2D(m_startPos, guidePos1, guidePos2, m_endPos);

	return bezierVersion.GetApproximateLength(numSubdivisions);
}

Vec2 CubicHermiteCurve::EvaluateAtApproximateDistance(float distance, int numSubdivisions)
{
	Vec2 guidePos1 = m_startPos + (m_startVel * .3333333f);
	Vec2 guidePos2 = m_endPos - (m_endVel * .3333333f);

	CubicBezierCurve2D bezierVersion = CubicBezierCurve2D(m_startPos, guidePos1, guidePos2, m_endPos);

	return bezierVersion.EvaluateAtApproximateDistance(distance, numSubdivisions);
}

