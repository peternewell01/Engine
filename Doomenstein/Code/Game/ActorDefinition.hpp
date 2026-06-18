#pragma once
#include "Game/ActorHandle.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Renderer/SpriteAnimDefinition.hpp"

class Texture;


struct Collision
{
	float m_physicsRadius = 0.f;
	float m_physicsHeight = 0.f;
	bool m_collidesWithWorld = false;
	bool m_collidesWithActors = false;
	bool m_dieOnCollide = false;
	FloatRange m_damageOnCollide = FloatRange(0.f, 0.f);
	float m_impulseOnCollide = 0.f;
};

struct Physics
{
	bool m_simulated = false;
	bool m_flying = false;
	float m_walkSpeed = 0.f;
	float m_runSpeed = 0.f;
	float m_drag = 0.f;
	float m_turnSpeed = 0.f;
};

struct ActorCameraData
{
	float m_eyeHeight = 0.f;
	float m_cameraFOVDegrees = 60.f;
};

struct AI
{
	bool m_aiEnabled = false;
	float m_sightRadius = 0.f;
	float m_sightAngle = 0.f;
};

struct Inventory
{
	Strings m_ownedWeapons;
};

struct AnimationGroup
{
	std::string m_name = "";
	bool m_scaleBySpeed = false;
	float m_secondsPerFrame = 0.f;
	SpriteAnimPlaybackType m_playbackType = SpriteAnimPlaybackType::ONCE;
	std::vector<Vec3> m_directions;
	std::vector<SpriteAnimDefinition*> m_animations;
};

struct VisualData
{
	Vec2 m_size = Vec2(0.f, 0.f);
	Vec2 m_pivot = Vec2(0.f, 0.f);
	BillboardType m_billboardType = BillboardType::NONE;
	bool m_renderLit = false;
	bool m_renderRounded = false;
	std::string m_shader = "";
	std::vector<AnimationGroup> m_animationGroups;
	Texture* m_texture = nullptr;
};

struct ActorSounds
{
	std::string m_name = "";
	std::string soundPath = "";
};


class ActorDefinition
{
public:
	ActorDefinition() {};
	ActorDefinition(Collision const& collisionData, Physics const& physicsData, ActorCameraData const& cameraData, AI const& aiData, Inventory inventory, bool visible, int health, int stun, float deathLifeTime, ActorFactions faction, bool canBePossessed, std::string const& name, VisualData const& visualData, bool dieOnSpawn, std::vector<ActorSounds> const& soundData);
	~ActorDefinition() = default;

	bool operator==(ActorDefinition const& compare);

	static std::vector<ActorDefinition> s_actorDefs;

public:
	bool m_isVisible = false;
	int m_health = 1;
	int m_stunHealth = 0;
	float m_corpseLifetime = 0.f;
	ActorFactions m_faction = ActorFactions::NEUTRAL;
	bool m_canBePossessed = false;
	bool m_dieOnSpawn = false;
	Collision m_collisionData;
	Physics m_physicsData;
	ActorCameraData m_cameraData;
	AI m_aiData;
	Inventory m_inventory;
	std::string m_name;
	VisualData m_visualData;
	std::vector<ActorSounds> m_soundData;
};