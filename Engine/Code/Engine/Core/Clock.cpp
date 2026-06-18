#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Math/MathUtils.hpp"

Clock g_systemClock = Clock();

Clock::Clock()
{
	m_stepSingleFrame = false;
	m_isPaused = false;
}

Clock::Clock(Clock& parent)
{
	m_parent = &parent;
	m_parent->AddChild(this);
	m_stepSingleFrame = false;
	m_isPaused = false;
}

Clock::~Clock()
{
	for (int childIndex = 0; childIndex < (int)m_children.size(); ++childIndex)
	{
		RemoveChild(m_children[childIndex]);
	}
}

void Clock::Reset()
{
	m_deltaSeconds = 0.0;
	m_timeScale = 1.0;
	m_frameCount = 0;
	m_isPaused = false;
	m_stepSingleFrame = false;
	m_maxDeltaSeconds = 0.1;

}

bool Clock::IsPaused() const
{
	return m_isPaused;
}

void Clock::Pause()
{
	m_isPaused = true;
	SetTimeScale(0.0);
}

void Clock::Unpause()
{
	m_isPaused = false;
	SetTimeScale(1.0);
}

void Clock::TogglePause()
{
	m_isPaused = !m_isPaused;
}

void Clock::StepSingleFrame()
{
	m_stepSingleFrame = true;
	Unpause();
}

void Clock::SetTimeScale(double timeScale)
{
	m_timeScale = timeScale;
}

void Clock::SetDeltaSecondsCap(double cap)
{
	m_maxDeltaSeconds = cap;
}

void Clock::SetMinDeltaSeconds(double minDelta)
{
	m_minDeltaSeconds = minDelta;
}

double Clock::GetTimeScale() const
{
	return m_timeScale;
}

double Clock::GetDeltaSeconds() const
{
	return m_deltaSeconds;
}

double Clock::GetTotalSeconds() const
{
	return m_totalSeconds;
}

double Clock::GetFrameRate() const
{
	return m_timeScale / m_deltaSeconds;
}

int Clock::GetFrameCount() const
{
	return m_frameCount;
}

Clock& Clock::GetSystemClock()
{
	return g_systemClock;
}

void Clock::TickSystemClock()
{
	g_systemClock.Tick();
}

void Clock::Tick()
{
	double currentTime = GetCurrentTimeSeconds();
	m_deltaSeconds = currentTime - m_lastUpdatedTimeInSeconds;
	m_deltaSeconds = static_cast<double>(GetClamped((float)m_deltaSeconds, 0.f, (float) m_maxDeltaSeconds));
	m_deltaSeconds *= m_timeScale;
	if (m_deltaSeconds <= m_minDeltaSeconds)
	{
		return;
	}
	Advance(m_deltaSeconds);
	m_lastUpdatedTimeInSeconds = currentTime;
	m_frameCount++;
}

void Clock::Advance(double deltaSeconds)
{
	m_totalSeconds += deltaSeconds;

	for (int childIndex = 0; childIndex < (int)m_children.size(); ++childIndex)
	{
		m_children[childIndex]->Tick();
	}

	if (m_stepSingleFrame)
	{
		Pause();
		m_stepSingleFrame = false;
	}
}

void Clock::AddChild(Clock* childClock)
{
	m_children.push_back(childClock);
}

void Clock::RemoveChild(Clock* childClock)
{
	for (int childIndex = 0; childIndex < (int)m_children.size(); ++childIndex)
	{
		if (m_children[childIndex] == childClock)
		{
			m_children.erase(m_children.begin() + childIndex);
		}
	}
}
