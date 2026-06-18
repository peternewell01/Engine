#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/CubicBezierCurve2D.hpp"


class CubicHermiteCurve
{
public:
	CubicHermiteCurve() = default;
	CubicHermiteCurve(Vec2 const& startPos, Vec2 const& startVel, Vec2 const& endPos, Vec2 const& endVel);
	CubicHermiteCurve(CubicBezierCurve2D const& bezierCurve);

	Vec2 EvaluateAtParametric(float parametricZeroToOne) const;
	float GetApproximateLength(int numSubdivisions = 64) const;
	Vec2 EvaluateAtApproximateDistance(float distance, int numSubdivisions = 64);

public:
	Vec2 m_startPos;
	Vec2 m_endPos;
	Vec2 m_startVel;
	Vec2 m_endVel;
};