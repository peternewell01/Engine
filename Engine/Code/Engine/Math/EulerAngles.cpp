#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"

EulerAngles::EulerAngles(float yaw, float pitch, float roll)
{
	m_yawDegrees = yaw;
	m_pitchDegrees = pitch;
	m_rollDegrees = roll;
}

Vec3 EulerAngles::GetForwardDir_IFwd_JLeft_KUp() const
{
	
	return Vec3(CosDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees), SinDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees), -SinDegrees(m_pitchDegrees));
}

Vec3 EulerAngles::GetForwardDir_IRight_JUp_KFwd() const
{
	return Vec3(CosDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees), SinDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees), -SinDegrees(m_pitchDegrees));

}

void EulerAngles::GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const
{
	out_forwardIBasis = GetForwardDir_IFwd_JLeft_KUp();

	out_leftJBasis = Vec3(CosDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * SinDegrees(m_rollDegrees) - SinDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
							SinDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * SinDegrees(m_rollDegrees) + CosDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
							SinDegrees(m_rollDegrees) * CosDegrees(m_pitchDegrees));

	out_upKBasis = Vec3(CosDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees) + SinDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
						SinDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees) - CosDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
						CosDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees));
}

void EulerAngles::GetAsVectors_IRight_JUp_KFwd(Vec3& out_rightIBasis, Vec3& out_upJBasis, Vec3& out_forwardKBasis) const
{
	out_rightIBasis = GetForwardDir_IFwd_JLeft_KUp();

	out_upJBasis = Vec3(CosDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * SinDegrees(m_rollDegrees) - SinDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
		SinDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * SinDegrees(m_rollDegrees) + CosDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
		SinDegrees(m_rollDegrees) * CosDegrees(m_pitchDegrees));

	out_forwardKBasis = Vec3(CosDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees) + SinDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
		SinDegrees(m_yawDegrees) * SinDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees) - CosDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
		CosDegrees(m_pitchDegrees) * CosDegrees(m_rollDegrees));
}

Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	float matrixValues[16] = { CosDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees),  
								SinDegrees(m_yawDegrees) * CosDegrees(m_pitchDegrees),
								-SinDegrees(m_pitchDegrees), 
								0.f,  
								CosDegrees(m_yawDegrees)* SinDegrees(m_pitchDegrees)* SinDegrees(m_rollDegrees) - SinDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
								SinDegrees(m_yawDegrees)* SinDegrees(m_pitchDegrees)* SinDegrees(m_rollDegrees) + CosDegrees(m_yawDegrees) * CosDegrees(m_rollDegrees),
								SinDegrees(m_rollDegrees)* CosDegrees(m_pitchDegrees),
								0.f,
								CosDegrees(m_yawDegrees)* SinDegrees(m_pitchDegrees)* CosDegrees(m_rollDegrees) + SinDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
								SinDegrees(m_yawDegrees)* SinDegrees(m_pitchDegrees)* CosDegrees(m_rollDegrees) - CosDegrees(m_yawDegrees) * SinDegrees(m_rollDegrees),
								CosDegrees(m_pitchDegrees)* CosDegrees(m_rollDegrees),
								0.f,
								0.f,
								0.f,
								0.f,
								1.f
							};

	Mat44 outMatrix = Mat44(&matrixValues[0]);

	return outMatrix;
}

Mat44 EulerAngles::GetAsMatrix_IRight_JUp_KFwd() const
{
	return Mat44();
}

void EulerAngles::SetFromText(char const* stringToParseFrom)
{
	std::string parseString = stringToParseFrom;
	Strings yawPitchRollStrings = SplitStringOnDelimiter(parseString, ',');

	m_yawDegrees = static_cast<float>(atof(yawPitchRollStrings[0].c_str()));
	m_pitchDegrees = static_cast<float>(atof(yawPitchRollStrings[1].c_str()));
	m_rollDegrees = static_cast<float>(atof(yawPitchRollStrings[2].c_str()));
}

void EulerAngles::operator=(EulerAngles const& copy)
{
	m_yawDegrees = copy.m_yawDegrees;
	m_pitchDegrees = copy.m_pitchDegrees;
	m_rollDegrees = copy.m_rollDegrees;
}

EulerAngles EulerAngles::operator*(float scalarValue)
{
	EulerAngles angles;
	angles.m_yawDegrees = m_yawDegrees * scalarValue;
	angles.m_pitchDegrees = m_pitchDegrees * scalarValue;
	angles.m_rollDegrees = m_rollDegrees * scalarValue;

	return angles;
}

void EulerAngles::operator+=(EulerAngles const& anglesToAdd)
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction)
{
	EulerAngles outAngles = EulerAngles();
	float shortestYawDisp = GetShortestAngularDispDegrees(from.m_yawDegrees, to.m_yawDegrees);
	outAngles.m_yawDegrees = Interpolate(from.m_yawDegrees, from.m_yawDegrees + shortestYawDisp, lerpFraction);
	outAngles.m_pitchDegrees = Interpolate(from.m_pitchDegrees, to.m_pitchDegrees, lerpFraction);
	outAngles.m_rollDegrees = Interpolate(from.m_rollDegrees, to.m_rollDegrees, lerpFraction);

	return outAngles;
}
