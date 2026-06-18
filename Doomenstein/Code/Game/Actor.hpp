#pragma once
#include "Game/ActorHandle.hpp"
#include "Game/Weapon.hpp"
#include "Game/ActorDefinition.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/EulerAngles.hpp"

class Map;
class Timer;
class Controller;
class VertexBuffer;
class IndexBuffer;

enum class ActorTypes
{
	SPAWN_POINT,
	MARINE,
	DEMON,
	SINISTAR,
	PLASMA_PROJECTILE,
	BLOOD_HIT,
	BULLET_HIT,
	LIGHTNING_BOLT,
	NUM,
};


class Actor
{
public:
	Actor(Map* gameMap, Vec3 const& position, EulerAngles const& orientation, Rgba8 const& color, float physicsHeight, float physicsRadius, bool isStatic, ActorHandle const& handle, ActorDefinition const& definition);
	~Actor();

	virtual void Update();
	void UpdatePhysics();
	void Damage(int damageToDeal, int stunToDeal);
	void GloryDie();
	void AddForce(Vec3 const& forceToAdd);
	void AddImpulse(Vec3 const& impulseToAdd);
	void OnCollide(Actor* otherActor);
	void OnPossessed(Controller* controller);
	void OnUnPossessed();
	void MoveInDirection(Vec3 const& direction, float speed);
	void TurnInDirection(float yawDegrees, float maxDegrees);
	virtual void Render() const;
	void GetModelTransform();
	void HandleCollision();
	void EquipWeapon(WeaponDefinition const& weapon);
	void PlayAnimation(std::string const& animName);
	void QueueActionForBeat(std::string const& action);

public:
	Vec3 m_position;
	Vec3 m_velocity = Vec3(0.f, 0.f, 0.f);
	Vec3 m_acceleration = Vec3(0.f, 0.f, 0.f);
	EulerAngles m_orientation;
	Rgba8 m_color;
	float m_height;
	float m_radius;
	bool m_isStatic = false;
	bool m_isDead = false;
	int m_health = 0;
	int m_stun = 0;
	Map* m_map;
	ActorHandle m_handle;
	ActorDefinition m_definition;
	bool isPossessedByPlayer = false;
	Weapon m_currentWeapon;
	std::vector<Weapon> m_weaponsInInventory;
	float m_corpseLifetime = 0.f;
	float m_elapsedDeathTime = 0.f;
	float m_eyeHeight = 0.f;
	Controller* m_controller = nullptr;
	Actor* actorToIgnore = nullptr;
	int m_currentAnimationGroup = 0;
	Controller* m_owner = nullptr;
	Timer* m_animTimer = nullptr;
	Timer* m_boundsTimer = nullptr;
	std::vector<std::string>m_queuedActions;
	bool m_isPerformingGlorykill = false;
	bool m_isGloryKilled = false;
	bool m_tooFarOutOfBounds = false;
	VertexBuffer* m_actorVBO = nullptr;
	IndexBuffer* m_actorIBO = nullptr;
};