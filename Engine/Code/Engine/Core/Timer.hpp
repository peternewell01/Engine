#pragma once

class Clock;


class Timer
{
public:
	explicit Timer(double period, const Clock* clock = nullptr);

	void Start();
	void Stop();

	double GetElapsedTime();
	double GetElapsedFraction();
	bool IsStopped();
	bool HasPeriodElapsed();
	
	bool DecrementPeriodIfElapsed();

	double m_startTime = -1.0;
	double m_period = 0.0;
	const Clock* m_clock = nullptr;
};