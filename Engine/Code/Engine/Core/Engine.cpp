#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Core/DevConsole.hpp"

Engine* g_engine = nullptr;

Engine::Engine(EngineConfig const& config) {
	
	m_config = config;

	if(m_config.m_inputConfig.m_isEnabled)			{ m_inputSystem = new InputSystem(m_config.m_inputConfig); }
	if(m_config.m_windowConfig.m_isEnabled)			{ m_window = new Window(m_config.m_windowConfig); }
	if(m_config.m_renderConfig.m_isEnabled)			{ m_renderer = new Renderer(m_config.m_renderConfig); }
	if(m_config.m_audioConfig.m_isEnabled)			{ m_audioSystem = new AudioSystem(m_config.m_audioConfig); }
	if(m_config.m_eventSystemConfig.m_isEnabled)	{ m_eventSystem = new EventSystem(m_config.m_eventSystemConfig); }
	if(m_config.m_devConsoleConfig.m_isEnabled)		{ m_devConsole = new DevConsole(m_config.m_devConsoleConfig); }
}

Engine::~Engine() {
	
	if(m_audioSystem)	{ m_audioSystem->Shutdown(); }
	if(m_inputSystem)	{ m_inputSystem->Shutdown(); }
	if(m_devConsole)	{ m_devConsole->Shutdown(); }
	if(m_renderer)		{ m_renderer->Shutdown(); }
	if(m_window)		{ m_window->Shutdown(); }
	if(m_eventSystem)	{ m_eventSystem->Shutdown(); }

	if (m_audioSystem) delete m_audioSystem;
	if (m_inputSystem) delete m_inputSystem;
	if (m_devConsole) delete m_devConsole;
	if (m_renderer) delete m_renderer;
	if (m_window) delete m_window;
	if (m_eventSystem) delete m_eventSystem;

	m_renderer = nullptr;
	m_inputSystem = nullptr;
	m_devConsole = nullptr;
	m_audioSystem = nullptr;
	m_window = nullptr;
	m_eventSystem = nullptr;
}

void Engine::Startup()
{
	if(m_window) { m_window->Startup(); }
	if(m_renderer) { m_renderer->Startup(); }
	if(m_devConsole) { m_devConsole->Startup(); }
	if(m_inputSystem) { m_inputSystem->Startup(); }
	if(m_audioSystem) { m_audioSystem->Startup(); }
	if(m_eventSystem) { m_eventSystem->Startup(); }
}

void Engine::BeginFrame() const 
{
	if(m_window) { m_window->BeginFrame(); }
	if(m_renderer) { m_renderer->BeginFrame(); }
	if(m_inputSystem) { m_inputSystem->BeginFrame(); }
	if(m_audioSystem) { m_audioSystem->BeginFrame(); }
	if(m_devConsole) { m_devConsole->BeginFrame(); }
	if(m_eventSystem) { m_eventSystem->BeginFrame(); }
}

void Engine::EndFrame() const 
{
	if(m_window) { m_window->EndFrame(); }
	if(m_renderer) { m_renderer->EndFrame(); }
	if(m_inputSystem) { m_inputSystem->EndFrame(); }
	if(m_audioSystem) { m_audioSystem->EndFrame(); }
	if(m_devConsole) { m_devConsole->EndFrame(); }
	if(m_eventSystem) { m_eventSystem->EndFrame(); }
}
