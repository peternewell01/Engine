#pragma once
#include <string>
#include "Game/ActorDefinition.hpp"
#include "Engine/Math/Vec2.hpp"

class SpriteAnimDefinition;
class Texture;

enum class WeaponTypes
{
	PISTOL,
	SHOTGUN,
	DEMON_MELEE,
	RAGE_MELEE,
	NUM,
};

struct HUDData
{

	std::string m_hudTexture;
	std::string m_reticleTexture;
	std::string m_weaponTexture;
	Vec2 m_reticleSize;
	Vec2 m_spriteSize;
	std::vector<AnimationGroup> m_animationGroups;
};

class WeaponDefinition
{
public:
	WeaponDefinition() {};
	WeaponDefinition(float refireTime, std::string name, float projectileCount, float cone, float range, float meleeAngle, float meleeRadius, ActorDefinition projectileActor, FloatRange const& damage, float impulse, float speed, HUDData const& hud, std::vector<ActorSounds> const& soundData, int ammo, float reloadTime, int stun, float perfectMod, float trauma);

	static std::vector<WeaponDefinition> s_weaponDefs;

public:
	float m_refireTime = 0.f;
	std::string m_name;
	float m_cone = 0.f;
	float m_range = 0.f;
	FloatRange m_damage = FloatRange(0.f, 0.f);
	float m_impulse = 0.f;
	ActorDefinition m_projectileActor;
	float m_projectileSpeed = 0.f;
	float m_projectileCount = 1.f;
	HUDData m_hudData;
	std::vector<ActorSounds> m_soundData;
	float m_reloadTime = 0.f;
	int m_ammo = 0;
	int m_stun = 0;
	float m_perfectModifier = 0;
	float m_meleeAngle;
	float m_meleeRadius;
	float m_traumaToInduce = 0.f;
};
