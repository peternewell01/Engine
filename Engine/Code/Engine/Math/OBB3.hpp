#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include <vector>

class OBB3
{
public:
	OBB3() = default;
	OBB3(Vec3 const& position, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis, Vec3 const& halfDimensions);
	~OBB3() = default;

	void GetCornerPoints(std::vector<Vec3>& cornerPoints) const;
	Vec3 GetLocalPosForWorldPos(Vec3 const& worldPos) const;
	Vec3 GetWorldPosForLocalPos(Vec3 const& localPos);
	void RotateAboutCenter(Mat44 const& transform);


public:
	Vec3 m_center;
	Vec3 m_iBasisNormal;
	Vec3 m_jBasisNormal;
	Vec3 m_kBasisNormal;
	Vec3 m_halfDimensions;

};
