#pragma once

class IntRange;

extern IntRange const ZERO;
extern IntRange const ONE;
extern IntRange const ZERO_TO_ONE;


class IntRange
{
public:
	IntRange();
	IntRange(int min, int max);
	~IntRange() = default;

	bool IsOnRange(int intToTest);
	bool IsOverlappingWith(IntRange compareRange);

	bool operator==(IntRange compare);
	bool operator!=(IntRange compare);
	void operator=(IntRange copy);

	int m_min;
	int m_max;
};