#pragma once
#include "Game/WeaponDefinition.hpp"
#include "Engine/Math/Vec3.hpp"

class Map;
class Actor;

enum class ShotResult
{
	GOOD_MISS,
	PERFECT_MISS,
	MISS_MISS,
	GOOD_HIT,
	PERFECT_HIT,
	MISS_HIT,
	NUM,
};

class Weapon
{
public:
	Weapon() {};
	Weapon(WeaponDefinition const& weaponDef, Map* map, Actor* owner);

	ShotResult Fire(Vec3 const& position, Vec3 const& forwardNormal);
	Vec3 GetRandomDirectionInCone(Vec3 const& coneNormal);

public:
	WeaponDefinition m_weaponDef;
	bool canFire = true;
	float fireCoolDown = 0.f;
	Actor* m_owner = nullptr;
	Map* m_map;
	int m_currentAnimationIndex = 0;
	int m_ammo = 0;
	int m_variationIndex = 0;
};