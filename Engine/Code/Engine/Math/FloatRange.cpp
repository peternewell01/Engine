#include "Engine/Math/FloatRange.hpp"


FloatRange const ZERO			= FloatRange();
FloatRange const ONE			= FloatRange( 1.f, 1.f );
FloatRange const ZERO_TO_ONE	= FloatRange( 0.f, 1.f );

FloatRange::FloatRange()
{
	m_min = 0;
	m_max = 0;
}

FloatRange::FloatRange( float min, float max )
{
	m_min = min;
	m_max = max;
}

bool FloatRange::IsOnRange( float floatToTest )
{
	if ( floatToTest <= m_max && floatToTest >= m_min )
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool FloatRange::IsOverlappingWith( FloatRange compareRange )
{
	if ( compareRange.m_min < m_max || compareRange.m_max > m_min )
	{
		return true;
	}
	else
	{
		return false;
	}
}


bool FloatRange::operator==( FloatRange compare )
{
	if ( compare.m_min == m_min && compare.m_max == m_max )
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool FloatRange::operator!=( FloatRange compare )
{
	if ( compare.m_min != m_min || compare.m_max != m_max )
	{
		return true;
	}
	else
	{
		return false;
	}
}

void FloatRange::operator=( FloatRange copy )
{
	m_min = copy.m_min;
	m_max = copy.m_max;
}
