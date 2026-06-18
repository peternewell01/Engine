#pragma once
#include "Engine/Math/Vec2.hpp"


class AnalogJoystick
{
	public:
		Vec2 GetPosition() const;
		float GetMagnitude() const;
		float GetOrientationDegrees() const;

		Vec2 GetRawUncorrectedPosition() const;
		float GetInnerDeadzoneFraction() const;
		float GetOuterDeadzoneFraction() const;

		void Reset();
		void SetDeadzoneThresholds(float normalizedInnerDeadzoneThreshold, float normalizedOuterDeadzoneThreshold);
		void UpdatePosition(float rawNormalizedX, float rawNormalizedY);

	protected:
		Vec2 m_rawPosition;
		Vec2 m_correctedPosition;
		float m_angleDegrees;
		float m_magnitude;
		float m_innerDeadZoneFraction = 0.00f;
		float m_outerDeadZoneFraction = 1.00f;
};