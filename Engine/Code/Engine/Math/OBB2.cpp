#include "Engine/Math/OBB2.hpp"

OBB2::OBB2(Vec2 center, Vec2 iBasis, Vec2 halfDimensions)
{
	m_center = center;
	m_iBasisNormal = iBasis;
	m_halfDimensions = halfDimensions;
}

void OBB2::GetCornerPoints(Vec2* out_fourCornerWorldPositions) const
{
	out_fourCornerWorldPositions[0] = m_center - Vec2(m_halfDimensions.x, m_halfDimensions.y);
	out_fourCornerWorldPositions[1] = m_center + Vec2(m_halfDimensions.x, -m_halfDimensions.y);
	out_fourCornerWorldPositions[2] = m_center + Vec2(m_halfDimensions.x, m_halfDimensions.y);
	out_fourCornerWorldPositions[3] = m_center + Vec2(-m_halfDimensions.x, m_halfDimensions.y);
}

Vec2 OBB2::GetLocalPosForWorldPos(Vec2 const& worldPos) const
{
	Vec2 localPos = worldPos - m_center;
	return localPos;
}

Vec2 OBB2::GetWorldPosForLocalPos(Vec2 const& localPos) const
{
	Vec2 worldPos = localPos;
	worldPos = m_center + (worldPos.x * m_iBasisNormal) + (worldPos.y * m_iBasisNormal.GetRotatedBy90Degrees());
	return worldPos;
}

void OBB2::RotateAboutCenter(float rotationDeltaDegrees)
{
	m_iBasisNormal.RotateDegrees(rotationDeltaDegrees);
	m_halfDimensions.RotateDegrees(rotationDeltaDegrees);
}
