#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Math/MathUtils.hpp"

Vec2 AnalogJoystick::GetPosition() const
{
	return m_correctedPosition;
}

float AnalogJoystick::GetMagnitude() const
{
	return m_magnitude;
}

float AnalogJoystick::GetOrientationDegrees() const
{
	return m_correctedPosition.GetOrientationDegrees();
}

Vec2 AnalogJoystick::GetRawUncorrectedPosition() const
{
	return m_rawPosition;
}

float AnalogJoystick::GetInnerDeadzoneFraction() const
{
	return m_innerDeadZoneFraction;
}

float AnalogJoystick::GetOuterDeadzoneFraction() const
{
	return m_outerDeadZoneFraction;
}

void AnalogJoystick::Reset()
{
	m_rawPosition.x = 0;
	m_rawPosition.y = 0;
	m_correctedPosition.x = 0;
	m_correctedPosition.y = 0;
	m_angleDegrees = 0;
	m_magnitude = 0;
}

void AnalogJoystick::SetDeadzoneThresholds(float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold)
{
		m_innerDeadZoneFraction = normalizedInnerDeadzoneThreshold;
		m_outerDeadZoneFraction = normalizedOuterDeadzoneThreshold;

}

void AnalogJoystick::UpdatePosition(float rawNormalizedX, float rawNormalizedY)
{
	m_rawPosition.x = rawNormalizedX;
	m_rawPosition.y = rawNormalizedY;

	m_angleDegrees = m_rawPosition.GetOrientationDegrees();
	m_magnitude = m_rawPosition.GetLength();

	

	

	 m_magnitude = RangeMapClamped(m_magnitude, m_innerDeadZoneFraction, m_outerDeadZoneFraction, 0.f, 1.f);

	
	m_correctedPosition = m_correctedPosition.MakeFromPolarDegrees(m_angleDegrees, m_magnitude);

	

}

