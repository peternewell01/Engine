#include "Game/Weapon.hpp"
#include "Game/Map.hpp"
#include "Game/Game.hpp"
#include "Game/Actor.hpp"
#include "Game/Player.hpp"
#include "Game/AIController.hpp"
#include "Game/MusicManager.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/DebugRender.hpp"
#include "Engine/Core/Clock.hpp"


Weapon::Weapon(WeaponDefinition const& weaponDef, Map* map, Actor* owner)
		:m_weaponDef(weaponDef)
{
	m_map = map;
	fireCoolDown = m_weaponDef.m_refireTime;
	m_owner = owner;
}

ShotResult Weapon::Fire(Vec3 const& position, Vec3 const& forwardNormal)
{

	ShotResult shotResult = ShotResult::MISS_MISS;
	

	if (canFire)
	{	
		float beatFraction = g_musicManager->GetFractionToNextBeat();
		float upperThreshold = g_gameConfigBlackboard.GetValue("beatEarlyThreshold", -1.f);
		float lowerThreshold = g_gameConfigBlackboard.GetValue("beatLateThreshold", -1.f);
		float stunToDeal = (float)m_weaponDef.m_stun;
		float damage = m_map->m_game->m_rng.RollRandomFloatInRange(m_weaponDef.m_damage.m_min, m_weaponDef.m_damage.m_max);
		float traumaToInduce = m_weaponDef.m_traumaToInduce;

		if (beatFraction < lowerThreshold || beatFraction > upperThreshold)
		{
			stunToDeal *= m_weaponDef.m_perfectModifier;
			damage *= m_weaponDef.m_perfectModifier;
			traumaToInduce *= m_weaponDef.m_perfectModifier;
		}

		if ((int)m_weaponDef.m_soundData.size() > 1)
		{
			m_variationIndex = m_variationIndex == 0 ? 1 : 0;
		}
		
		SoundID fireSound = g_engine->m_audioSystem->CreateOrGetSound(m_weaponDef.m_soundData[m_variationIndex].soundPath, AudioPlayMode::MODE_3D);
		g_engine->m_audioSystem->StartSoundAt(fireSound, m_owner->m_position, false, .3f);
		m_owner->PlayAnimation("Attack");

		
		if (m_weaponDef.m_name == WeaponDefinition::s_weaponDefs[(int)WeaponTypes::PISTOL].m_name)
		{
			//DebugAddWorldArrow(position, position + (forwardNormal * m_weaponDef.m_range), .1f, 1.f, Rgba8::Blue(255), Rgba8::Black(255), DebugRenderMode::X_RAY);
			canFire = false;
			
			RaycastResult3D vsTiles = m_map->RaycastVsTile3D(position, forwardNormal, m_weaponDef.m_range);
			RaycastResult3D vsActors = m_map->RaycastVsActors(position, forwardNormal, m_weaponDef.m_range, m_owner);

			if (vsActors.m_impactDist >= 0 && vsActors.m_impactDist < vsTiles.m_impactDist || vsActors.m_didImpact && !vsTiles.m_didImpact)
			{
				for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
				{
					Actor* actor = m_map->m_actors[actorIndex];
					if (actor != nullptr)
					{
						if (IsPointInsideCylinder(vsActors.m_impactPos + (vsActors.m_rayFwdNormal * .1f), actor->m_radius, actor->m_position, actor->m_position + Vec3(0.f, 0.f, actor->m_height)))
						{
							actor->Damage((int)damage, (int)stunToDeal);
							actor->AddImpulse(forwardNormal * m_weaponDef.m_impulse);
							if (!actor->isPossessedByPlayer && actor->m_controller != nullptr && !actor->m_isDead && actor->m_definition.m_name != "Sinistar")
							{
								AIController* controller = m_map->GetAIControllerFromHandle(actor->m_handle);
								controller->DamagedBy(m_owner->m_handle);
							}
							SpawnInfo spawnInfo;
							spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT];
							spawnInfo.position = vsActors.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT].m_collisionData.m_physicsHeight));
							spawnInfo.isStatic = true;
							m_map->SpawnNewActor(spawnInfo);

							if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
							{
								shotResult = ShotResult::GOOD_HIT;
							}
							if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
							{
								shotResult = ShotResult::PERFECT_HIT;
							}
							if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
							{
								shotResult = ShotResult::MISS_HIT;
								if (m_map->m_actors[actorIndex]->m_stun <= 0)
								{
									m_map->m_actors[actorIndex]->m_stun = 1;
								}
							}
							
							break;
						}
					}
				}
			}
			else
			{
				if (vsTiles.m_didImpact)
				{
					SpawnInfo spawnInfo;
					spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT];
					spawnInfo.position = vsTiles.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT].m_collisionData.m_physicsHeight));;
					spawnInfo.isStatic = true;
					m_map->SpawnNewActor(spawnInfo);

					
				}
				

				if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
				{
					shotResult = ShotResult::GOOD_MISS;
				}
				if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
				{
					shotResult = ShotResult::PERFECT_MISS;
				}
				if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
				{
					shotResult = ShotResult::MISS_MISS;
				}
			}
		}
		if (m_weaponDef.m_name == WeaponDefinition::s_weaponDefs[(int)WeaponTypes::DEMON_MELEE].m_name)
		{
			if (!m_owner->isPossessedByPlayer)
			{
				AIController* aiController = nullptr;
				canFire = false;
				for (int controllerIndex = 0; controllerIndex < (int)m_map->m_aiControllers.size(); ++controllerIndex)
				{
					if (m_map->m_aiControllers[controllerIndex]->m_possessedHandle == m_owner->m_handle)
					{
						aiController = m_map->m_aiControllers[controllerIndex];
					}
				}
				Actor* targetActor = nullptr;
				if (aiController != nullptr)
				{
					if (aiController->m_targetedActor != ActorHandle::INVALID)
					{
						targetActor = m_map->GetActorByHandle(aiController->m_targetedActor);
						if (targetActor != nullptr)
						{
							Vec2 flatOtherCoords = Vec2(targetActor->m_position.x, targetActor->m_position.y);
							Vec2 flatStartCoords = Vec2(position.x, position.y);
							Vec2 flatForward = Vec2(forwardNormal.x, forwardNormal.y);
							if (IsPointInsideDirectedSector2D(flatOtherCoords, flatStartCoords, flatForward.GetNormalized(), m_owner->m_definition.m_aiData.m_sightAngle, m_owner->m_definition.m_aiData.m_sightRadius))
							{
								Vec3 rayEnd = Vec3(position + (forwardNormal * m_weaponDef.m_range));
								RaycastResult2D result = RaycastVsDisc2D(flatStartCoords, flatStartCoords + (flatForward * m_weaponDef.m_range), flatOtherCoords, targetActor->m_radius);
								if (result.m_didImpact)
								{

									targetActor->Damage((int)damage, (int)stunToDeal);
									targetActor->AddImpulse(Vec3(flatForward.x, flatForward.y, 0.f) * m_weaponDef.m_impulse);
								}

							}
						}
					}
				}
				
			}

		}
		if (m_weaponDef.m_name == WeaponDefinition::s_weaponDefs[(int)WeaponTypes::SHOTGUN].m_name)
		{
			canFire = false;
			for (int shotIndex = 0; shotIndex < m_weaponDef.m_projectileCount; ++shotIndex)
			{
				Vec3 coneNormal = GetRandomDirectionInCone(forwardNormal.GetNormalized()).GetNormalized();
				RaycastResult3D vsTiles = m_map->RaycastVsTile3D(position, coneNormal, m_weaponDef.m_range);
				RaycastResult3D vsActors = m_map->RaycastVsActors(position, coneNormal, m_weaponDef.m_range, m_owner);
				if (vsActors.m_didImpact && vsTiles.m_didImpact)
				{
					if (vsActors.m_impactDist >= 0 && vsActors.m_impactDist < vsTiles.m_impactDist)
					{
						for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
						{
							Actor* actor = m_map->m_actors[actorIndex];
							if (actor != nullptr && actor != m_owner && actor->m_definition.m_name != "BulletHit" && actor->m_definition.m_name != "BloodSplatter")
							{
								if (IsPointInsideCylinder(vsActors.m_impactPos + (vsActors.m_rayFwdNormal * .1f), actor->m_radius, actor->m_position, actor->m_position + Vec3(0.f, 0.f, actor->m_height)))
								{
									
									actor->Damage((int)damage, (int)stunToDeal);
									actor->AddImpulse(forwardNormal * m_weaponDef.m_impulse);

									SpawnInfo spawnInfo;
									spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT];
									spawnInfo.position = vsActors.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT].m_collisionData.m_physicsHeight));
									spawnInfo.isStatic = true;
									m_map->SpawnNewActor(spawnInfo);

									if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
									{
										shotResult = ShotResult::GOOD_HIT;
									}
									if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
									{
										shotResult = ShotResult::PERFECT_HIT;
									}
									if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
									{
										shotResult = ShotResult::MISS_HIT;
										if (m_map->m_actors[actorIndex]->m_stun <= 0)
										{
											m_map->m_actors[actorIndex]->m_stun = 1;
										}
									}


									break;
								}
							}
						}
					}
					else
					{
						SpawnInfo spawnInfo;
						spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT];
						spawnInfo.position = vsTiles.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT].m_collisionData.m_physicsHeight));;
						spawnInfo.isStatic = true;
						m_map->SpawnNewActor(spawnInfo);

						if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
						{
							shotResult = ShotResult::GOOD_MISS;
						}
						if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
						{
							shotResult = ShotResult::PERFECT_MISS;
						}
						if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
						{
							shotResult = ShotResult::MISS_MISS;
						}
					}
				}
				if (vsActors.m_didImpact && !vsTiles.m_didImpact)
				{
					for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
					{
						Actor* actor = m_map->m_actors[actorIndex];
						if (actor != nullptr && actor != m_owner && actor->m_definition.m_name != "BulletHit" && actor->m_definition.m_name != "BloodSplatter")
						{
							if (IsPointInsideCylinder(vsActors.m_impactPos + (vsActors.m_rayFwdNormal * .1f), actor->m_radius, actor->m_position, actor->m_position + Vec3(0.f, 0.f, actor->m_height)))
							{
								
								actor->Damage((int)damage, (int)stunToDeal);
								actor->AddImpulse(forwardNormal * m_weaponDef.m_impulse);
								if (!actor->isPossessedByPlayer && actor->m_controller != nullptr && !actor->m_isDead && actor->m_definition.m_name != "Sinistar")
								{
									AIController* controller = m_map->GetAIControllerFromHandle(actor->m_handle);
									controller->DamagedBy(m_owner->m_handle);
								}
								SpawnInfo spawnInfo;
								spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT];
								spawnInfo.position = vsActors.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BLOOD_HIT].m_collisionData.m_physicsHeight));
								spawnInfo.isStatic = true;
								m_map->SpawnNewActor(spawnInfo);

								if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
								{
									shotResult = ShotResult::GOOD_HIT;
								}
								if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
								{
									shotResult = ShotResult::PERFECT_HIT;
								}
								if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
								{
									shotResult = ShotResult::MISS_HIT;
									if (m_map->m_actors[actorIndex]->m_stun <= 0)
									{
										m_map->m_actors[actorIndex]->m_stun = 1;
									}
								}
								break;
							}
						}
					}
				}
				if (vsTiles.m_didImpact && !vsActors.m_didImpact)
				{
					SpawnInfo spawnInfo;
					spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT];
					spawnInfo.position = vsTiles.m_impactPos - Vec3(0.f, 0.f, (ActorDefinition::s_actorDefs[(int)ActorTypes::BULLET_HIT].m_collisionData.m_physicsHeight));;
					spawnInfo.isStatic = true;
					m_map->SpawnNewActor(spawnInfo);

					if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
					{
						shotResult = ShotResult::GOOD_MISS;
					}
					if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
					{
						shotResult = ShotResult::PERFECT_MISS;
					}
					if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
					{
						shotResult = ShotResult::MISS_MISS;
					}
				}
			}
		}

		if (m_weaponDef.m_name == WeaponDefinition::s_weaponDefs[(int)WeaponTypes::RAGE_MELEE].m_name)
		{
			canFire = false;
			for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
			{
				if (m_map->m_actors[actorIndex] != nullptr && m_map->m_actors[actorIndex] != m_owner)
				{
					Vec2 flatOtherCoords = Vec2(m_map->m_actors[actorIndex]->m_position.x, m_map->m_actors[actorIndex]->m_position.y);
					Vec2 flatStartCoords = Vec2(position.x, position.y);
					Vec2 flatForward = Vec2(forwardNormal.x, forwardNormal.y);
					if (IsPointInsideDirectedSector2D(flatOtherCoords, flatStartCoords, flatForward.GetNormalized(), m_weaponDef.m_meleeAngle, m_weaponDef.m_meleeRadius))
					{
						m_map->m_actors[actorIndex]->Damage((int)damage, (int)stunToDeal);
						m_map->m_actors[actorIndex]->AddImpulse(Vec3(flatForward.x, flatForward.y, 0.f) * m_weaponDef.m_impulse);
						
						if (beatFraction > upperThreshold && beatFraction < .9f || beatFraction < lowerThreshold && beatFraction > .05f)
						{
							shotResult = ShotResult::GOOD_HIT;
						}
						if (beatFraction > upperThreshold && beatFraction > .9f || beatFraction < lowerThreshold && beatFraction < .05f)
						{
							shotResult = ShotResult::PERFECT_HIT;
						}
						if (beatFraction > lowerThreshold && beatFraction < upperThreshold)
						{
							shotResult = ShotResult::MISS_HIT;
							if (m_map->m_actors[actorIndex]->m_stun <= 0)
							{
								m_map->m_actors[actorIndex]->m_stun = 1;
							}
						}
					}
				}
			}
		}
	}
	return shotResult;
	
}

Vec3 Weapon::GetRandomDirectionInCone(Vec3 const& coneNormal)
{
	float possibleOffset = m_weaponDef.m_cone;
	float randomX = m_map->m_game->m_rng.RollRandomFloatInRange(-possibleOffset, possibleOffset);
	float randomY = m_map->m_game->m_rng.RollRandomFloatInRange(-possibleOffset, possibleOffset);
	float randomZ = m_map->m_game->m_rng.RollRandomFloatInRange(-possibleOffset, possibleOffset);

	Vec3 randomConeOffset = Vec3(randomX, randomY, randomZ);



	return coneNormal + randomConeOffset;
}
