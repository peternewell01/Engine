#include "Game/Actor.hpp"
#include "Game/Game.hpp"
#include "Game/Map.hpp"
#include "Game/App.hpp"
#include "Game/Tile.hpp"
#include "Game/AIController.hpp"
#include "Game/Player.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Timer.hpp"
#include <vector>

Actor::Actor(Map* gameMap, Vec3 const& position, EulerAngles const& orientation, Rgba8 const& color, float physicsHeight, float physicsRadius, bool isStatic, ActorHandle const& handle, ActorDefinition const& definition)
{
 	m_position = position;
	m_orientation = orientation;
	m_color = color;
	m_height = physicsHeight;
	m_radius = physicsRadius;
	m_isStatic = isStatic;
	m_map = gameMap;
	m_handle = handle;
	m_definition = definition;
	m_health = m_definition.m_health;
	m_corpseLifetime = m_definition.m_corpseLifetime;
	m_eyeHeight = m_definition.m_cameraData.m_eyeHeight;
	m_stun = m_definition.m_stunHealth;
	if ((int)m_definition.m_inventory.m_ownedWeapons.size() > 0)
	{
		for (int weaponIndex = 0; weaponIndex < (int)definition.m_inventory.m_ownedWeapons.size(); ++weaponIndex)
		{
			if (definition.m_inventory.m_ownedWeapons[weaponIndex] == "Pistol")
			{
				m_weaponsInInventory.push_back(Weapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL], m_map, this));
			}
			if (definition.m_inventory.m_ownedWeapons[weaponIndex] == "Shotgun")
			{
				m_weaponsInInventory.push_back(Weapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::SHOTGUN], m_map, this));
			}
			if (definition.m_inventory.m_ownedWeapons[weaponIndex] == "DemonMelee")
			{
				m_weaponsInInventory.push_back(Weapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::DEMON_MELEE], m_map, this));
			}
			if (definition.m_inventory.m_ownedWeapons[weaponIndex] == "RageMelee")
			{
				m_weaponsInInventory.push_back(Weapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::RAGE_MELEE], m_map, this));
			}
		}

		m_currentWeapon = m_weaponsInInventory[0];
	}

	

	if (m_definition.m_dieOnSpawn)
	{
		m_isDead = true;
	}

	m_actorVBO = g_engine->m_renderer->CreateVertexBuffer(sizeof(Vertex_PCUTBN), sizeof(Vertex_PCUTBN));
	m_actorIBO = g_engine->m_renderer->CreateIndexBuffer(sizeof(unsigned int));
	
}

Actor::~Actor()
{
	delete m_actorVBO;
	m_actorVBO = nullptr;
	
	delete m_actorIBO;
	m_actorIBO = nullptr;
}

void Actor::Update()
{
	if (m_definition.m_name != "SpawnPoint")
	{
		if (m_boundsTimer != nullptr)
		{
			if (m_boundsTimer->HasPeriodElapsed())
			{
				m_health = 0;
			}
		}
		
		if (m_health <= 0 && m_definition.m_name != "PlasmaProjectile")
		{
			m_isDead = true;
			if (m_isGloryKilled)
			{
				PlayAnimation("GloryDeath");
			}
			else
			{
				PlayAnimation("Death");
			}
			
		}

		if (m_isDead)
		{
			m_elapsedDeathTime += static_cast<float>(m_map->m_game->m_gameClock->GetDeltaSeconds());

		}
		else if (m_stun <= 0 && m_definition.m_name != "PlasmaProjectile")
		{
			float interpFraction = CosDegrees((float)m_animTimer->GetElapsedTime() * 300.f);
			interpFraction = RangeMap(interpFraction, -1.f, 1.f, 0.f, 1.f);
			m_color = Interpolate(Rgba8::Orange(255), Rgba8::White(255), interpFraction);
			if (m_animTimer != nullptr && m_animTimer->HasPeriodElapsed())
			{
				m_stun = m_definition.m_stunHealth;
				m_color = Rgba8::White(255);
			}
		}
		else
		{
			
			if (!m_currentWeapon.canFire)
			{
				m_currentWeapon.fireCoolDown -= (float)m_map->m_game->m_gameClock->GetDeltaSeconds();
				if (m_currentWeapon.fireCoolDown <= 0.f)
				{
					m_currentWeapon.fireCoolDown = m_currentWeapon.m_weaponDef.m_refireTime;
					m_currentWeapon.canFire = true;
				}
			}
			if (m_animTimer != nullptr && m_animTimer->HasPeriodElapsed())
			{
				PlayAnimation("Walk");
			}
			if (m_animTimer == nullptr)
			{
				PlayAnimation("Walk");
			}
			HandleCollision();
			UpdatePhysics();
		}
	}
}

void Actor::UpdatePhysics()
{
	if (!m_definition.m_physicsData.m_flying)
	{
		m_velocity.z = 0.f;
	}

	AddForce(-m_velocity * m_definition.m_physicsData.m_drag);
	
	m_velocity += m_acceleration * static_cast<float>(m_map->m_game->m_gameClock->GetDeltaSeconds());
	
	if (m_definition.m_name != "Sinistar")
	{
		m_position += m_velocity * static_cast<float>(m_map->m_game->m_gameClock->GetDeltaSeconds());
	}

	m_acceleration = Vec3(0.f, 0.f, 0.f);
}

void Actor::Damage(int damageToDeal, int stunToDeal)
{
	if (damageToDeal == 0 && stunToDeal == 0)
	{
		return;
	}
	m_health -= damageToDeal;
	m_stun -= stunToDeal;
	ActorSounds hurtSound;
	ActorSounds deathSound;
	for (int soundIndex = 0; soundIndex < (int)m_definition.m_soundData.size(); ++soundIndex)
	{
		if (m_definition.m_soundData[soundIndex].m_name == "Hurt")
		{
			hurtSound = m_definition.m_soundData[soundIndex];
		}
		if (m_definition.m_soundData[soundIndex].m_name == "Death")
		{
			deathSound = m_definition.m_soundData[soundIndex];
		}
	}
	if (m_health <= 0)
	{
		m_health = 0;
		SoundID sound = g_engine->m_audioSystem->CreateOrGetSound(deathSound.soundPath, AudioPlayMode::MODE_3D);
		g_engine->m_audioSystem->StartSoundAt(sound, m_position, false, .5f);
		return;
	}
	if (m_stun <= 0)
	{
		PlayAnimation("Stun");
		return;
	}
	SoundID sound = g_engine->m_audioSystem->CreateOrGetSound(hurtSound.soundPath, AudioPlayMode::MODE_3D);
	g_engine->m_audioSystem->StartSoundAt(sound, m_position, false, .15f);
	PlayAnimation("Hurt");
}

void Actor::GloryDie()
{
	ActorSounds deathSound;
	for (int soundIndex = 0; soundIndex < (int)m_definition.m_soundData.size(); ++soundIndex)
	{
		if (m_definition.m_soundData[soundIndex].m_name == "Death")
		{
			deathSound = m_definition.m_soundData[soundIndex];
		}
	}
	m_health = 0;
	SoundID sound = g_engine->m_audioSystem->CreateOrGetSound(deathSound.soundPath, AudioPlayMode::MODE_3D);
	g_engine->m_audioSystem->StartSoundAt(sound, m_position, false);
	m_isGloryKilled = true;
}

void Actor::AddForce(Vec3 const& forceToAdd)
{
	m_acceleration += forceToAdd;
}

void Actor::AddImpulse(Vec3 const& impulseToAdd)
{
	m_velocity += impulseToAdd;
}

void Actor::OnCollide(Actor* otherActor)
{
	
	if (otherActor != nullptr)
	{
		if (m_definition.m_name == "PlasmaProjectile" && otherActor->m_definition.m_name == "Sinistar")
		{
			return;
		}
		float randomDamage = m_map->m_game->m_rng.RollRandomFloatInRange(m_definition.m_collisionData.m_damageOnCollide.m_min, m_definition.m_collisionData.m_damageOnCollide.m_max);
		otherActor->Damage((int)randomDamage, 0);
		otherActor->AddImpulse(m_velocity * m_definition.m_collisionData.m_impulseOnCollide);

	}
	if (m_definition.m_collisionData.m_dieOnCollide)
	{
		m_isDead = true;
		for (int animationIndex = 0; animationIndex < (int)m_definition.m_visualData.m_animationGroups.size(); ++animationIndex)
		{
			if (m_definition.m_visualData.m_animationGroups[animationIndex].m_name == "Death")
			{
				m_currentAnimationGroup = animationIndex;
			}
		}
	}

	
}

void Actor::OnPossessed(Controller* controller)
{
	m_controller = controller;
	if (m_definition.m_name == "Marine")
	{
		EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL]);
	}
 	if (m_definition.m_name == "Demon")
	{
		EquipWeapon(WeaponDefinition::s_weaponDefs[(int)WeaponTypes::DEMON_MELEE]);
	}
}

void Actor::OnUnPossessed()
{
	m_controller = nullptr;
}

void Actor::MoveInDirection(Vec3 const& direction, float speed)
{
	Vec3 directionNormal = direction.GetNormalized();
	AddForce(directionNormal * speed * m_definition.m_physicsData.m_drag);
}

void Actor::TurnInDirection(float yawDegrees, float maxDegrees)
{
	m_orientation.m_yawDegrees = GetTurnedTowardDegrees(m_orientation.m_yawDegrees, yawDegrees, maxDegrees);
}

void Actor::Render() const
{
 	std::vector<Vertex_PCUTBN> actorVerts;
	std::vector<unsigned int> indexes;

	if (m_definition.m_name != "SpawnPoint" && m_owner != m_map->m_currentCam)
	{
		
	}
}

void Actor::GetModelTransform()
{
	Mat44 transformMat = Mat44::MakeTranslation3D(m_position);
	transformMat.Append(m_orientation.GetAsMatrix_IFwd_JLeft_KUp());
	g_engine->m_renderer->SetModelConsts(transformMat, m_color);
}

void Actor::HandleCollision()
{
	if (!m_isStatic)
	{
		if (m_definition.m_collisionData.m_collidesWithActors)
		{
			std::vector<Actor*> actorArray = m_map->m_actors;

			for (int actorIndex = 0; actorIndex < (int)actorArray.size(); ++actorIndex)
			{
				if (actorArray[actorIndex] != nullptr && actorArray[actorIndex]->m_definition.m_collisionData.m_collidesWithActors)
				{
					Actor* actorToCompare = actorArray[actorIndex];

					if (actorToCompare != this && actorToCompare != actorToIgnore && !actorToCompare->m_isDead)
					{
						if (m_position.z >= actorToCompare->m_position.z + actorToCompare->m_height || m_position.z + m_height <= actorToCompare->m_position.z)
						{
							continue;
						}
						if (actorToCompare->m_definition.m_name == "PlasmaProjectile" && m_definition.m_name == "PlasmaProjectile" || actorToCompare->m_definition.m_name == "Sinistar" && m_definition.m_name == "PlasmaProjectile" || actorToCompare->m_definition.m_name == "PlasmaProjectile" && m_definition.m_name == "Sinistar")
						{
							continue;
						}
						else
						{
							Vec2 flatPos = Vec2(m_position.x, m_position.y);
							bool collided = false;

							if (actorToCompare->m_definition.m_name == "PlasmaProjectile")
							{
								collided = DoCylindersOverlap(m_position, m_radius, m_height, actorToCompare->m_position, actorToCompare->m_radius, actorToCompare->m_height);
							}
							else
							{
								collided = PushDiscOutOfFixedDisc2D(flatPos, m_radius, Vec2(actorToCompare->m_position.x, actorToCompare->m_position.y), actorToCompare->m_radius);
							}

							m_position.x = flatPos.x;
							m_position.y = flatPos.y;
							if (collided)
							{
								OnCollide(actorToCompare);
							}
						}
					}
					else if (actorToCompare != this && actorToCompare != actorToIgnore && m_definition.m_name == "Marine" && actorToCompare->m_definition.m_name == "LightningBolt")
					{
						Vec2 flatPos = Vec2(m_position.x, m_position.y);
						bool collided = false;

						if (actorToCompare->m_definition.m_name == "PlasmaProjectile")
						{
							collided = DoCylindersOverlap(m_position, m_radius, m_height, actorToCompare->m_position, actorToCompare->m_radius, actorToCompare->m_height);
						}
						else
						{
							collided = PushDiscOutOfFixedDisc2D(flatPos, m_radius, Vec2(actorToCompare->m_position.x, actorToCompare->m_position.y), actorToCompare->m_radius);
						}

						m_position.x = flatPos.x;
						m_position.y = flatPos.y;
						if (collided)
						{
							float randomDamage = m_map->m_game->m_rng.RollRandomFloatInRange(actorToCompare->m_definition.m_collisionData.m_damageOnCollide.m_min, actorToCompare->m_definition.m_collisionData.m_damageOnCollide.m_max);
							Damage((int)randomDamage, 0);
							AddImpulse(m_velocity * actorToCompare->m_definition.m_collisionData.m_impulseOnCollide);
						}
					}
				}
			}
		}
		


		if (m_definition.m_collisionData.m_collidesWithWorld)
		{
			IntVec3 intPosCoords;
			intPosCoords.x = RoundDownToInt(m_position.x);
			intPosCoords.y = RoundDownToInt(m_position.y);
			intPosCoords.z = RoundDownToInt(m_position.z);

			Tile* northTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x, intPosCoords.y + 1, intPosCoords.z));
			Tile* westTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x - 1, intPosCoords.y, intPosCoords.z));
			Tile* southTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x, intPosCoords.y - 1, intPosCoords.z));
			Tile* eastTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x + 1, intPosCoords.y, intPosCoords.z));
			Tile* northWestTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x - 1, intPosCoords.y + 1, intPosCoords.z));
			Tile* southWestTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x - 1, intPosCoords.y - 1, intPosCoords.z));
			Tile* southEastTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x + 1, intPosCoords.y - 1, intPosCoords.z));
			Tile* northEastTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x + 1, intPosCoords.y + 1, intPosCoords.z));
			Tile* aboveTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x, intPosCoords.y, intPosCoords.z + 1));
			Tile* currentTile = m_map->GetTileAtCoords(IntVec3(intPosCoords.x, intPosCoords.y, intPosCoords.z));

			if (northTile != nullptr && m_map->IsTileSolid(*northTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)northTile->m_tileCoords.x, (float)northTile->m_tileCoords.y, (float)northTile->m_tileCoords.x + 1.f, (float)northTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (westTile != nullptr && m_map->IsTileSolid(*westTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)westTile->m_tileCoords.x, (float)westTile->m_tileCoords.y, (float)westTile->m_tileCoords.x + 1.f, (float)westTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (southTile != nullptr && m_map->IsTileSolid(*southTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)southTile->m_tileCoords.x, (float)southTile->m_tileCoords.y, (float)southTile->m_tileCoords.x + 1.f, (float)southTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (eastTile != nullptr && m_map->IsTileSolid(*eastTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)eastTile->m_tileCoords.x, (float)eastTile->m_tileCoords.y, (float)eastTile->m_tileCoords.x + 1.f, (float)eastTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (northWestTile != nullptr && m_map->IsTileSolid(*northWestTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)northWestTile->m_tileCoords.x, (float)northWestTile->m_tileCoords.y, (float)northWestTile->m_tileCoords.x + 1.f, (float)northWestTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (southWestTile != nullptr && m_map->IsTileSolid(*southWestTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)southWestTile->m_tileCoords.x, (float)southWestTile->m_tileCoords.y, (float)southWestTile->m_tileCoords.x + 1.f, (float)southWestTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (southEastTile != nullptr && m_map->IsTileSolid(*southEastTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)southEastTile->m_tileCoords.x, (float)southEastTile->m_tileCoords.y, (float)southEastTile->m_tileCoords.x + 1.f, (float)southEastTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (northEastTile != nullptr && m_map->IsTileSolid(*northEastTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)northEastTile->m_tileCoords.x, (float)northEastTile->m_tileCoords.y, (float)northEastTile->m_tileCoords.x + 1.f, (float)northEastTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (currentTile != nullptr && m_map->IsTileSolid(*currentTile))
			{
				Vec2 flatPos = Vec2(m_position.x, m_position.y);
				bool collided = PushDiscOutOfFixedAABB2D(flatPos, m_radius, AABB2((float)currentTile->m_tileCoords.x, (float)currentTile->m_tileCoords.y, (float)currentTile->m_tileCoords.x + 1.f, (float)currentTile->m_tileCoords.y + 1.f));
				m_position.x = flatPos.x;
				m_position.y = flatPos.y;
				if (collided)
				{
					OnCollide(nullptr);
				}
				currentTile = m_map->GetTileAtCoords(IntVec3((int)flatPos.x, (int)flatPos.y, intPosCoords.z));
				if (currentTile != nullptr && m_map->IsTileSolid(*currentTile))
				{
					if (!m_tooFarOutOfBounds)
					{
						m_tooFarOutOfBounds = true;
						if (m_boundsTimer != nullptr)
						{
							m_boundsTimer = new Timer(3.0, m_map->m_game->m_gameClock);
						}
						else
						{
							delete m_boundsTimer;
							m_boundsTimer = nullptr;
							m_boundsTimer = new Timer(3.0, m_map->m_game->m_gameClock);
							m_boundsTimer->Start();
						}

					}
				}
				if (currentTile == nullptr)
				{
					m_health = 0;
				}


			}
			if (currentTile == nullptr)
			{
				m_health = 0;
			}
			if (currentTile != nullptr && !m_map->IsTileSolid(*currentTile))
			{
				m_tooFarOutOfBounds = false;
				if (m_boundsTimer != nullptr)
				{
					m_boundsTimer->Stop();
				}

			}
			if (aboveTile != nullptr && aboveTile->m_tileType == TileType::CEILING)
			{
				Vec3 tileFloatCoords = Vec3((float)aboveTile->m_tileCoords.x, (float)aboveTile->m_tileCoords.y, (float)aboveTile->m_tileCoords.z);
				bool collided = PushCylinderOutOfFixedAABB3D(m_position, m_radius, m_height, AABB3(tileFloatCoords, Vec3(tileFloatCoords.x + 1.f, tileFloatCoords.y + 1.f, tileFloatCoords.z + 1.f)));
				if (collided)
				{
					OnCollide(nullptr);
				}
			}
			if (currentTile != nullptr && currentTile->m_tileType == TileType::FLOOR)
			{
				IntVec3 topOfCylinderCoords = IntVec3((int)m_position.x, (int)m_position.y, (int)(m_position.z + m_height));
				Tile* topOfCylinderTile = m_map->GetTileAtCoords(topOfCylinderCoords);
				if (topOfCylinderTile != nullptr && topOfCylinderTile->m_tileType == TileType::AIR)
				{
					Vec3 tileFloatCoords = Vec3((float)currentTile->m_tileCoords.x, (float)currentTile->m_tileCoords.y, (float)currentTile->m_tileCoords.z);
					float offsetAmount = (tileFloatCoords.z + 1.f) - m_position.z;
					m_position.z += offsetAmount;
					OnCollide(nullptr);
				}
			}
		}
		

	}

	
}

void Actor::EquipWeapon(WeaponDefinition const& weapon)
{
	bool isWeaponInInventory = false;
	int weaponNum = 0;

	for (int weaponIndex = 0; weaponIndex < (int)m_weaponsInInventory.size(); ++weaponIndex)
	{
		if (weapon.m_name == m_weaponsInInventory[weaponIndex].m_weaponDef.m_name)
		{
			isWeaponInInventory = true;
			weaponNum = weaponIndex;
			break;
		}
	}

	if (isWeaponInInventory)
	{
		m_currentWeapon = m_weaponsInInventory[weaponNum];
	}
}

void Actor::PlayAnimation(std::string const& animName)
{
	for (int animIndex = 0; animIndex < (int)m_definition.m_visualData.m_animationGroups.size(); ++animIndex)
	{
		if (m_definition.m_visualData.m_animationGroups[animIndex].m_name == animName)
		{
			m_currentAnimationGroup = animIndex;
			break;
		}
	}

	int endFrameIndex = m_definition.m_visualData.m_animationGroups[m_currentAnimationGroup].m_animations[0]->GetSpriteDefAtTime(100.f).GetSpriteIndex();
	int startFrameIndex = m_definition.m_visualData.m_animationGroups[m_currentAnimationGroup].m_animations[0]->GetSpriteDefAtTime(0).GetSpriteIndex();
	int numFrames = (endFrameIndex - startFrameIndex) + 1;

	float animationTime = m_definition.m_visualData.m_animationGroups[m_currentAnimationGroup].m_secondsPerFrame * (float)numFrames;
	if (m_animTimer == nullptr)
	{
		m_animTimer = new Timer((double)animationTime, m_map->m_game->m_gameClock);
		m_animTimer->Start();
	}
	else
	{
		m_animTimer->Stop();
		delete m_animTimer;
		m_animTimer = nullptr;
		m_animTimer = new Timer((double)animationTime, m_map->m_game->m_gameClock);
		m_animTimer->Start();
	}
}

void Actor::QueueActionForBeat(std::string const& action)
{
	if (action == "GloryDie")
	{
		m_queuedActions.clear();
		m_queuedActions.push_back(action);
	}
	else
	{
		m_queuedActions.push_back(action);
	}
}

