#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Clock.hpp"

Timer::Timer(double period, const Clock* clock)
{
	m_period = period;
	m_clock = clock;
}

void Timer::Start()
{
	m_startTime = m_clock->GetTotalSeconds();
}

void Timer::Stop()
{
	m_startTime = -1.0;
}

double Timer::GetElapsedTime()
{
	if (IsStopped())
	{
		return 0.0;
	}
	else
	{
		return m_clock->GetTotalSeconds() - m_startTime;
	}
}

double Timer::GetElapsedFraction()
{
	double elapsedTime = GetElapsedTime();
	return elapsedTime / m_period;
}

bool Timer::IsStopped()
{
	if (m_startTime < 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Timer::HasPeriodElapsed()
{
	if (!IsStopped())
	{
		double elapsedTime = GetElapsedTime();
		if (elapsedTime > m_period)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}

bool Timer::DecrementPeriodIfElapsed()
{
	if (HasPeriodElapsed())
	{
		m_startTime += m_period;
		return true;
	}
	else
	{
	return false;
	}
}

