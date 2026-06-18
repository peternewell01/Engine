#include "Game/App.hpp"
#include "Game/GameCommon.hpp"
#include "Game/Game.hpp"
#include "Game/Map.hpp"
#include "Game/MusicManager.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/DebugRender.hpp"

App* g_theApp = nullptr;

Rgba8* clearColor = new Rgba8(100, 100, 100, 255);

App::App() 
{
	EngineConfig engineConfig;
	XmlDocument gameConfig;
	gameConfig.LoadFile("Data/GameConfig.xml");
	g_gameConfigBlackboard.PopulateFromXmlDocument(*gameConfig.FirstChildElement());
	engineConfig.m_windowConfig.m_clientAspect = g_gameConfigBlackboard.GetValue("windowAspect", -1.f);
	engineConfig.m_windowConfig.m_windowTitle = "Doomenstein";
	engineConfig.m_devConsoleConfig.m_fontName = "Data/Fonts/SquirrelFixedFont";
	engineConfig.m_devConsoleConfig.m_topOfDevConsole = SCREEN_SIZE_Y;
	g_engine = new Engine(engineConfig);
	g_engine->Startup();
	DebugRenderConfig debugRenderConfig;
	debugRenderConfig.m_renderer = g_engine->m_renderer;
	debugRenderConfig.m_fontPath = "Data/Fonts/";
	debugRenderConfig.m_fontName = "SquirrelFixedFont";
	DebugRenderSystemStartup(debugRenderConfig);

 	g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/Test_StbiFlippedAndOpenGL.png");
	g_engine->m_renderer->BindTexture(nullptr);
	m_game = new Game();

	SubscribeEventCallbackFunction("Quit", Event_QuitGame);
	g_engine->m_devConsole->AddLine(Rgba8::White(255), "This is a test line");
	m_appClock = new Clock(Clock::GetSystemClock());

}


App::~App()
{
	delete m_game;
	delete g_engine;
	DebugRenderSystemShutdown();

	g_engine = nullptr;
	m_game = nullptr;
	
}

void App::Run()
{
	while (!isQuitting())			
	{

		RunFrame();

	}
}

void App::RunFrame()
{
		Clock::TickSystemClock();
		if (m_isSlowMo) {
			Clock::GetSystemClock().SetTimeScale(.1);
		}

		BeginFrame();
		Update();
		Render();
		EndFrame();

		if (m_pauseAfterNextUpdate) {
			m_isPaused = true;
			m_pauseAfterNextUpdate = false;
		}

		if (m_game->m_isGameOver)
		{
			delete m_game;
			m_game = nullptr;
			m_game = new Game();
		}
}

void App::Update()
{

	HandleMouseStates();
	UpdateInput();
	if (m_isPaused) {
		Clock::GetSystemClock().SetTimeScale(0.0);
	}

	m_game->Update();
	g_engine->m_inputSystem->Update();

	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_ACCENT))
	{
		g_engine->m_devConsole->ToggleMode();
	}
}

void App::BeginFrame()
{
	
	g_engine->BeginFrame();
	DebugRenderBeginFrame();
}

void App::EndFrame()
{
	g_engine->EndFrame();
	DebugRenderEndFrame();
}

void App::Render() const
{
	g_engine->m_renderer->ClearScreen(*clearColor);

	m_game->Render();

	g_engine->m_renderer->BeginCamera(*m_game->m_uiCamera);

	g_engine->m_devConsole->Render(AABB2(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y)));

	g_engine->m_renderer->BeginCamera(*m_game->m_uiCamera);
}

void App::UpdateInput()
{
	XboxController controller = g_engine->m_inputSystem->GetController(0);
	if (g_engine->m_inputSystem->WasKeyJustPressed(KEYCODE_ESC) || controller.WasButtonJustPressed(XboxButtonID::B)) {
		if (m_game->m_currentState == GAMEPLAY_MODE)
		{
			g_musicManager->StopMusic();
			g_musicManager->m_currentTrack = &g_musicManager->m_music;
			delete m_game;
			m_game = nullptr;

			m_game = new Game();
		}
		else
		{
			SetIsQuitting(true);
		}
	}
}

void App::HandleMouseStates()
{
	if (!g_engine->m_window->IsWindowActive() || g_engine->m_devConsole->IsOpen() || m_game->m_currentState == ATTRACT_MODE)
	{
		g_engine->m_inputSystem->SetCursorMode(CursorMode::POINTER);
	}
	else
	{
		g_engine->m_inputSystem->SetCursorMode(CursorMode::FPS);
	}
	
}

bool App::Event_QuitGame(NamedStrings& args)
{
	(void)(args);
	g_theApp->SetIsQuitting(true);
	return false;
}

void App::SetIsQuitting(bool quittingValue)
{
	m_isQuitting = quittingValue;
}

bool App::isQuitting() const
{
	return m_isQuitting;
}

