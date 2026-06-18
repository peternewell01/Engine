#pragma once

class FloatRange;

extern FloatRange const ZERO;
extern FloatRange const ONE;
extern FloatRange const ZERO_TO_ONE;

class FloatRange
{
public:
	FloatRange();
	FloatRange(float min, float max);
	~FloatRange() = default;

	bool IsOnRange(float floatToTest);
	bool IsOverlappingWith(FloatRange compareRange);

	bool operator==(FloatRange compare);
	bool operator!=(FloatRange compare);
	void operator=(FloatRange copy);

	float m_min;
	float m_max;
};