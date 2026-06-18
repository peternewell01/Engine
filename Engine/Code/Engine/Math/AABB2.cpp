#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"

AABB2 AABB2::ZERO_TO_ONE = AABB2(0.f, 0.f, 1.f, 1.f);

AABB2::~AABB2()
{

}

AABB2::AABB2()
{

}

AABB2::AABB2(AABB2 const& copyFrom)
{
	m_mins = copyFrom.m_mins;
	m_maxs = copyFrom.m_maxs;
}

AABB2::AABB2(float minX, float minY, float maxX, float maxY)
{
	m_mins.x = minX;
	m_mins.y = minY;
	m_maxs.x = maxX;
	m_maxs.y = maxY;
}

AABB2::AABB2(Vec2 const& mins, Vec2 const& maxs)
{
	m_mins = mins;
	m_maxs = maxs;
}

bool AABB2::IsPointInside(Vec2 const& point) const
{
	if (point.x > m_mins.x && point.x < m_maxs.x)
	{
		if (point.y > m_mins.y && point.y < m_maxs.y)
		{
			return true;
		}
	}
	return false;
}

Vec2 const AABB2::GetCenter() const
{
	float centerX = Interpolate(m_mins.x, m_maxs.x, .5f);
	float centerY = Interpolate(m_mins.y, m_maxs.y, .5f);
	return Vec2(centerX, centerY);
}

Vec2 const AABB2::GetDimensions() const
{
	float lengthX = (m_maxs.x - m_mins.x);
	float lengthY = (m_maxs.y - m_mins.y);
	return Vec2(lengthX, lengthY);
}

Vec2 const AABB2::GetNearestPoint(Vec2 const& referencePosition) const
{
	if (IsPointInside(referencePosition))
	{
		return referencePosition;
	}
	else
	{
		return Vec2(GetClamped(referencePosition.x, m_mins.x, m_maxs.x), GetClamped(referencePosition.y, m_mins.y, m_maxs.y));
	}
}

Vec2 const AABB2::GetPointAtUV(Vec2 const& uv) const
{
	return Vec2(Interpolate(m_mins.x, m_maxs.x, uv.x), Interpolate(m_mins.y, m_maxs.y, uv.y));
}

Vec2 const AABB2::GetUVForPoint(Vec2 const& point) const
{
	return Vec2(GetFractionWithinRange(point.x, m_mins.x, m_maxs.x), GetFractionWithinRange(point.y, m_mins.y, m_maxs.y));
}

void AABB2::Translate(Vec2 const& translationToApply)
{
	m_mins += translationToApply;
	m_maxs += translationToApply;
}

void AABB2::SetCenter(Vec2 const& newCenter)
{
	float centerDisplacementX = newCenter.x - GetCenter().x;
	float centerDisplacementY = newCenter.y - GetCenter().y;
	m_mins.x += centerDisplacementX;
	m_maxs.x += centerDisplacementX;
	m_mins.y += centerDisplacementY;
	m_maxs.y += centerDisplacementY;
}

void AABB2::SetDimensions(Vec2 const& newDimensions)
{
	Vec2 center = GetCenter();
	float halfXDimension = newDimensions.x * .5f;
	float halfYDimension = newDimensions.y * .5f;
	m_mins.x = center.x - halfXDimension;
	m_mins.y = center.y - halfYDimension;

	m_maxs.x = center.x + halfXDimension;
	m_maxs.y = center.y + halfYDimension;
}

void AABB2::StretchToIncludePoint(Vec2 const& pointToInclude)
{
	if (IsPointInside(pointToInclude))
	{
		return;
	}
	else
	{
		if (m_mins.x > pointToInclude.x)
		{
			m_mins.x = pointToInclude.x;
		}
		if (m_mins.y > pointToInclude.y)
		{
			m_mins.y = pointToInclude.y;
		}
		if (m_maxs.x < pointToInclude.x)
		{
			m_maxs.x = pointToInclude.x;
		}
		if (m_maxs.y < pointToInclude.y)
		{
			m_maxs.y = pointToInclude.y;
		}
	}
}

