#include "Engine/Math/IntRange.hpp"

IntRange const ZERO				= IntRange();
IntRange const ONE				= IntRange(1, 1);
IntRange const ZERO_TO_ONE		= IntRange(0, 1);

IntRange::IntRange()
{
	m_min = 0;
	m_max = 0;
}

IntRange::IntRange(int min, int max)
{
	m_min = min;
	m_max = max;
}

bool IntRange::IsOnRange(int intToTest)
{
	if (intToTest <= m_max && intToTest >= m_min)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool IntRange::IsOverlappingWith(IntRange compareRange)
{
	if (compareRange.m_min < m_max || compareRange.m_max > m_min)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool IntRange::operator!=(IntRange compare)
{
	if (m_max != compare.m_max || m_min != compare.m_min)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool IntRange::operator==(IntRange compare)
{
	if(m_max == compare.m_max && m_min == compare.m_min)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void IntRange::operator=(IntRange copy)
{
	m_min = copy.m_min;
	m_max = copy.m_max;
}

