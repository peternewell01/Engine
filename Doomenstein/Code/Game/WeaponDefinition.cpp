#include "Game/WeaponDefinition.hpp"

std::vector<WeaponDefinition> WeaponDefinition::s_weaponDefs;

WeaponDefinition::WeaponDefinition(float refireTime, std::string name, float projectileCount, float cone, float range, float meleeAngle, float meleeRadius, ActorDefinition projectileActor, FloatRange const& damage, float impulse, float speed, HUDData const& hud, std::vector<ActorSounds> const& soundData, int ammo, float reloadTime, int stun, float perfectMod, float trauma)
{
	m_refireTime = refireTime;
	m_name = name;
	m_cone = cone;
	m_range = range;
	m_projectileActor = projectileActor;
	m_damage = damage;
	m_impulse = impulse;
	m_projectileSpeed = speed;
	m_projectileCount = projectileCount;
	m_hudData = hud;
	m_soundData = soundData;
	m_ammo = ammo;
	m_reloadTime = reloadTime;
	m_stun = stun;
	m_perfectModifier = perfectMod;
	m_meleeAngle = meleeAngle;
	m_meleeRadius = meleeRadius;
	m_traumaToInduce = trauma;
}
