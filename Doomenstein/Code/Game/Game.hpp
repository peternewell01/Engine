#pragma once
#include "Game/GameCommon.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/RandomNumberGenerator.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Vertex.hpp"

class Camera;
class Player;
class Debris;
class Prop;
class Map;
class Clock;

constexpr int MAX_PLAYER_LIVES = 4;
constexpr float MAX_SHOT_COOLDOWN = .1f;


enum GameState 
{
	ATTRACT_MODE,
	LOBBY_MODE,
	GAMEPLAY_MODE,
	LEVEL_SELECT_MODE,
	VICTORY_SCREEN,
	GAME_OVER_SCREEN,
	NUM_GAMEMODES
};


class Game 
{
public:
	Game();
	~Game();

public:
	void Update();
	void Render() const;
	void DebugRender() const;

	void PlaySound(SoundID sound);
	void PlayDelayedSound(SoundID sound, float delaySeconds);

private:
	void UpdateAttractMode();
	void UpdateLobbyMode();
	void UpdateLevelSelect();
	void UpdateEndScreen();
	void UpdateCamera();

	void UpdateInput();
	void UpdateController();

	void RenderAttractMode() const;
	void RenderLobbyMode() const;
	void RenderLevelSelect() const;
	void RenderEndScreen() const;
	void RenderPauseScreen() const;
	void RenderGrid() const;

	void RenderHUD() const;


	static bool Command_SetSunPosition(EventArgs& args);

public:
	void KillAllEntities();
		
private:
	void DeleteGarbageEntities();
	
public:
	std::vector<Player*> m_players;
	std::vector<Map*> m_loadedMaps;
	Camera* m_uiCamera				= nullptr;
	Clock* m_gameClock				= nullptr;
	Map* m_currentMap				= nullptr;
	BitmapFont* m_testFont			= nullptr;
	RandomNumberGenerator m_rng;
	Camera* m_debugCam				= nullptr;
	SoundPlaybackID m_music =			0;

	GameState m_currentState = ATTRACT_MODE;
	GameState m_nextState = ATTRACT_MODE;

	float m_trauma =			0.f;
	
	bool m_renderingDebug = false;
	bool m_isGameOver =		false;
	bool m_isEndlessMode = true;
	bool m_sinistarSpawned = false;
	
private:
	float m_camShake =					0.f;
	Vec2 m_worldCameraMinOrtho;
	Vec2 m_worldCameraMaxOrtho;
	Vec3 m_sunDirection;
	float m_sunIntensity;
	float m_ambientIntensity;
	bool m_keyboardJoined = false;
	bool m_controllerJoined = false;
	int m_currentlySelectedLevel = 0;
	bool m_leftIsPressed = false;
	bool m_rightIsPressed = false;
	int m_framesWHeldFor = 0;
};