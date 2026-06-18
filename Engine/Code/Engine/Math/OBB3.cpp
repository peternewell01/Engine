#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/MathUtils.hpp"

OBB3::OBB3(Vec3 const& position, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis, Vec3 const& halfDimensions)
{
	m_center = position;
	m_iBasisNormal = iBasis;
	m_jBasisNormal = jBasis;
	m_kBasisNormal = kBasis;
	m_halfDimensions = halfDimensions;
}

void OBB3::GetCornerPoints(std::vector<Vec3>& cornerPoints) const
{
	Vec3 iBasisStep = (m_halfDimensions.x * m_iBasisNormal);
	Vec3 jBasisStep = (m_halfDimensions.y * m_jBasisNormal);
	Vec3 kBasisStep = (m_halfDimensions.z * m_kBasisNormal);

	Vec3 vertA = m_center - iBasisStep - jBasisStep - kBasisStep;
	Vec3 vertB = m_center - iBasisStep + jBasisStep - kBasisStep;
	Vec3 vertC = m_center - iBasisStep + jBasisStep + kBasisStep;
	Vec3 vertD = m_center - iBasisStep - jBasisStep + kBasisStep;
	Vec3 vertE = m_center + iBasisStep - jBasisStep - kBasisStep;
	Vec3 vertF = m_center + iBasisStep + jBasisStep - kBasisStep;
	Vec3 vertG = m_center + iBasisStep + jBasisStep + kBasisStep;
	Vec3 vertH = m_center + iBasisStep - jBasisStep + kBasisStep;

	cornerPoints.push_back(vertA);
	cornerPoints.push_back(vertB);
	cornerPoints.push_back(vertC);
	cornerPoints.push_back(vertD);

	cornerPoints.push_back(vertE);
	cornerPoints.push_back(vertF);
	cornerPoints.push_back(vertG);
	cornerPoints.push_back(vertH);
}

Vec3 OBB3::GetLocalPosForWorldPos(Vec3 const& worldPos) const
{
	return worldPos - m_center;
}

Vec3 OBB3::GetWorldPosForLocalPos(Vec3 const& localPos)
{
	Vec3 kBasisNormal = CrossProduct3D(m_iBasisNormal, m_jBasisNormal);

	return m_center + (m_iBasisNormal * localPos.x) + (m_jBasisNormal * localPos.y) + (kBasisNormal * localPos.z);
}

void OBB3::RotateAboutCenter(Mat44 const& transform)
{
	TransformPosition3D(m_iBasisNormal, transform);
	TransformPosition3D(m_jBasisNormal, transform);
}
