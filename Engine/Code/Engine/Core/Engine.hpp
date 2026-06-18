#pragma once
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/EventSystem.hpp"

class Engine;
class Renderer;
class InputSystem;
class AudioSystem;
class Window;


extern Engine* g_engine;


struct EngineConfig
{
	AudioConfig m_audioConfig;
	InputConfig m_inputConfig;
	RenderConfig m_renderConfig;
	WindowConfig m_windowConfig;
	DevConsoleConfig m_devConsoleConfig;
	EventSystemConfig m_eventSystemConfig;
};


class Engine {
public:
	Engine(EngineConfig const& config);
	~Engine();
	void Startup();
	void BeginFrame() const;
	void EndFrame() const;

public: 
	Renderer* m_renderer = nullptr;
	InputSystem* m_inputSystem = nullptr;
	AudioSystem* m_audioSystem = nullptr;
	Window* m_window = nullptr;
	DevConsole* m_devConsole = nullptr;
	EventSystem* m_eventSystem = nullptr;
	EngineConfig m_config;
};