#pragma once


class Game;
class App;
class NamedStrings;
class Clock;

extern App* g_theApp;

class App 
{
public:
	App();
	~App();

public:
	void Run();
	void RunFrame();
	void Update();
	void BeginFrame();
	void EndFrame();
	void Render() const;

	void SetIsQuitting(bool quittingValue);
	bool isQuitting() const;
	void UpdateInput();
	void HandleMouseStates();

	static bool Event_QuitGame( NamedStrings& args );

public:
	Game*			m_game;
	Clock*			m_appClock;
	double			m_timeAtLastFrame;
	
	bool			m_isQuitting = false;
	bool			m_isPaused = false;
	bool			m_pauseAfterNextUpdate = false;
	bool			m_isSlowMo = false;
};