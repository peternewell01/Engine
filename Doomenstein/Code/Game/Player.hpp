#pragma once
#include "Game/Controller.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Game/Weapon.hpp"

class Camera;
class Game;
class Map;
class Timer;
struct RaycastResult3D;
class Texture;
class SpriteAnimDefinition;
class SpriteSheet;


enum class RageStates
{
	NORMAL,
	RAGE_STARTUP,
	WAITING_FOR_RAGE,
	RAGING,
	NUM
};


class Player : public Controller
{

public:
	Player(Game* theGame, Map* theMap);
	~Player();

	void Update(float deltaSeconds);
	void Render() const;
	void UpdateInput(float deltaSeconds);
	void UpdateActor(float deltaSeconds);
	void UpdateController(float deltaSeconds);
	void UpdateCamera();
	void QueueActionForBeat(std::string const& action);
	void GloryKill();
	void Rage();

	Mat44 GetModelToWorldTransform() const;

public:
	bool m_isAccelerating = false;
	float m_moveSpeed = 1.f;
	float m_rollSpeed = 90.f;
	Camera* m_playerCam = nullptr;
	Camera* m_playerUICam = nullptr;
	Game* m_game = nullptr;
	Vec3		m_position;
	Vec3		m_velocity;
	EulerAngles m_orientation;
	EulerAngles m_angularVelocity;
	Rgba8 m_color = Rgba8::White(255);
	RaycastResult3D m_raycastResult;
	float m_testActorMoveSpeed = 1.f;
	int m_playerIndex = 0;
	int m_controllerIndex = -1;
	AABB2 m_viewport = AABB2(Vec2(0.f, 0.f), Vec2(1600.f, 800.f));
	float m_rageAccrued = 150.f;
	std::vector<std::string> m_queuedActions;
	Timer* m_gloryKillTimer = nullptr;
	Timer* m_rageTimer = nullptr;
	Timer* m_uiBeatTimer = nullptr;
	RageStates m_rageState = RageStates::NORMAL;
	NamedStrings m_rageConfig;
	SpriteSheet* m_butlerSheet = nullptr;
	float m_currentFov = 60.f;
	float m_trauma = 0.f;
	int attackIndex = 1;
	int activeButlerIndex = 0;
	int score = 0;
	bool m_shotThisBeat = false;
	ShotResult shotResult;
};