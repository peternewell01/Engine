#pragma once
//#include "Engine/Math/Vec3.hpp"

struct Vec3;
struct Mat44;

struct EulerAngles
{
public:
	EulerAngles() = default;
	EulerAngles(float yaw, float pitch, float roll);
	Vec3 GetForwardDir_IFwd_JLeft_KUp() const;
	Vec3 GetForwardDir_IRight_JUp_KFwd() const;
	void GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const;
	void GetAsVectors_IRight_JUp_KFwd(Vec3& out_rightIBasis, Vec3& out_upJBasis, Vec3& out_forwardKBasis) const;
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const;
	Mat44 GetAsMatrix_IRight_JUp_KFwd() const;
	void SetFromText(char const* stringToParseFrom);

	void operator =(EulerAngles const& copy);
	void operator +=(EulerAngles const& anglesToAdd);
	EulerAngles operator *(float scalarValue);

	friend EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction);

public:
	float m_yawDegrees = 0.f;
	float m_pitchDegrees = 0.f;
	float m_rollDegrees = 0.f;


};