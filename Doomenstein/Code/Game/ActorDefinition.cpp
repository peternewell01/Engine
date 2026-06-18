#include "Game/ActorDefinition.hpp"

bool ActorDefinition::operator==(ActorDefinition const& compare)
{
	bool collideWithWorld = m_collisionData.m_collidesWithWorld == compare.m_collisionData.m_collidesWithWorld;
	bool collideWithActors = m_collisionData.m_collidesWithActors == compare.m_collisionData.m_collidesWithActors;
	bool damageOnCollide = m_collisionData.m_damageOnCollide == compare.m_collisionData.m_damageOnCollide;
	bool dieOnCollide = m_collisionData.m_dieOnCollide == compare.m_collisionData.m_dieOnCollide;
	bool impulseOnCollide = m_collisionData.m_impulseOnCollide == compare.m_collisionData.m_impulseOnCollide;
	bool physicsHeight = m_collisionData.m_physicsHeight == compare.m_collisionData.m_physicsHeight;
	bool physicsRadius = m_collisionData.m_physicsRadius == compare.m_collisionData.m_physicsRadius;
	bool drag = m_physicsData.m_drag == compare.m_physicsData.m_drag;
	bool flying = m_physicsData.m_flying == compare.m_physicsData.m_flying;
	bool simulated = m_physicsData.m_simulated == compare.m_physicsData.m_simulated;
	bool runSpeed = m_physicsData.m_runSpeed == compare.m_physicsData.m_runSpeed;
	bool walkSpeed = m_physicsData.m_walkSpeed == compare.m_physicsData.m_walkSpeed;
	bool turnSpeed = m_physicsData.m_turnSpeed == compare.m_physicsData.m_turnSpeed;
	bool camFov = m_cameraData.m_cameraFOVDegrees == compare.m_cameraData.m_cameraFOVDegrees;
	bool eyeHeight = m_cameraData.m_eyeHeight == compare.m_cameraData.m_eyeHeight;
	bool aiEnabled = m_aiData.m_aiEnabled == compare.m_aiData.m_aiEnabled;
	bool sightRadius = m_aiData.m_sightRadius == compare.m_aiData.m_sightRadius;
	bool sightAngle = m_aiData.m_sightAngle == compare.m_aiData.m_sightAngle;
	bool isVisible = m_isVisible == compare.m_isVisible;
	bool health = m_health == compare.m_health;
	bool corpseLifetime = m_corpseLifetime == compare.m_corpseLifetime;
	bool faction = m_faction == compare.m_faction;
	bool canBePossessed = m_canBePossessed == compare.m_canBePossessed;

	if (collideWithWorld && collideWithActors && damageOnCollide && dieOnCollide && impulseOnCollide && physicsHeight && physicsRadius && drag && flying && simulated
		&& runSpeed && walkSpeed && turnSpeed && camFov && eyeHeight && aiEnabled && sightRadius && sightAngle && isVisible && health && corpseLifetime && faction && canBePossessed)
	{
		return true;
	}
	else
	{
		return false;
	}


}

std::vector<ActorDefinition> ActorDefinition::s_actorDefs;

ActorDefinition::ActorDefinition(Collision const& collisionData, Physics const& physicsData, ActorCameraData const& cameraData, AI const& aiData, Inventory inventory, bool visible, int health, int stun, float deathLifeTime, ActorFactions faction, bool canBePossessed, std::string const& name, VisualData const& visualData, bool dieOnSpawn, std::vector<ActorSounds> const& soundData)
{
	m_collisionData = collisionData;
	m_physicsData = physicsData;
	m_cameraData = cameraData;
	m_aiData = aiData;
	m_inventory = inventory;
	m_isVisible = visible;
	m_health = health;
	m_corpseLifetime = deathLifeTime;
	m_faction = faction;
	m_canBePossessed = canBePossessed;
	m_name = name;
	m_visualData = visualData;
	m_dieOnSpawn = dieOnSpawn;
	m_soundData = soundData;
	m_stunHealth = stun;
}
