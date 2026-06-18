#include "Game/AIController.hpp"
#include "Game/Map.hpp"
#include "Game/App.hpp"
#include "Game/Player.hpp"
#include "Game/Game.hpp"
#include "Game/Actor.hpp"
#include "Game/MusicManager.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"

AIController::AIController(Map* theMap)
			:Controller(theMap)
{
	
	
}

void AIController::Update()
{
	if (m_targetedActor == ActorHandle::INVALID)
	{
		if (m_map->m_game->m_players.size() > 0)
		{
			if (m_map->m_game->m_players[0]->m_possessedHandle != ActorHandle::INVALID)
			{
				m_targetedActor = m_map->m_game->m_players[0]->GetActor()->m_handle;
			}
		}
	}
	
	if (m_possessedHandle != ActorHandle::INVALID)
	{
		if (m_targetedActor != ActorHandle::INVALID)
		{
			if (GetActor()->m_stun <= 0)
			{
				return;
			}
			Actor* target = m_map->GetActorByHandle(m_targetedActor);
// 			for (int playerNum = 0; playerNum < (int)m_map->m_game->m_players.size(); ++playerNum)
// 			{
// 				
// 			}
			if (target != nullptr && !target->m_isPerformingGlorykill)
			{
				Vec3 direction = target->m_position - GetActor()->m_position;
				float yawDegrees = direction.GetOrientationAboutZDegrees();
				GetActor()->TurnInDirection(yawDegrees, GetActor()->m_definition.m_physicsData.m_turnSpeed);
				float distanceToActorSquared = GetDistance3D(GetActor()->m_position, target->m_position);
				if (distanceToActorSquared > (GetActor()->m_radius + target->m_radius + .01f))
				{
					GetActor()->MoveInDirection(direction, GetActor()->m_definition.m_physicsData.m_walkSpeed);
				}
				if (GetActor()->m_currentWeapon.canFire)
				{
					float beatFraction = g_musicManager->GetFractionToNextBeat();
					float upperThreshold = g_gameConfigBlackboard.GetValue("beatEarlyThreshold", -1.f);
					float lowerThreshold = g_gameConfigBlackboard.GetValue("beatLateThreshold", -1.f);

					if (beatFraction < upperThreshold && beatFraction > lowerThreshold)
					{
						QueueActionForBeat("Fire");
					}
					else
					{
						GetActor()->m_currentWeapon.Fire(GetActor()->m_position, GetActor()->m_orientation.GetForwardDir_IFwd_JLeft_KUp());

					}
				}
				
				
			}
			else
			{
				m_targetedActor = ActorHandle::INVALID;
			}

			
		}
		else
		{
			for (int actorIndex = 0; actorIndex < (int)m_map->m_actors.size(); ++actorIndex)
			{
				if (m_map->m_actors[actorIndex] != nullptr)
				{
					if (m_possessedHandle != m_map->m_actors[actorIndex]->m_handle)
					{
						Vec2 flatCoords = Vec2(GetActor()->m_position.x, GetActor()->m_position.y);
						Vec2 otherCoords = Vec2(m_map->m_actors[actorIndex]->m_position.x, m_map->m_actors[actorIndex]->m_position.y);
						Vec3 forwardNormal = GetActor()->m_orientation.GetForwardDir_IFwd_JLeft_KUp();
						Vec2 flatForward = Vec2(forwardNormal.x, forwardNormal.y);
						float sightRadius = GetActor()->m_definition.m_aiData.m_sightRadius;

						if (IsPointInsideDirectedSector2D(otherCoords, flatCoords, flatForward.GetNormalized(), GetActor()->m_definition.m_aiData.m_sightAngle, sightRadius))
						{
							if (m_map->m_actors[actorIndex]->m_definition.m_faction == ActorFactions::MARINE)
							{
								RaycastResult3D result = RaycastVsZCylinder3D(GetActor()->m_position, m_map->m_actors[actorIndex]->m_position, m_map->m_actors[actorIndex]->m_radius, m_map->m_actors[actorIndex]->m_position, m_map->m_actors[actorIndex]->m_height);
								RaycastResult3D vsTile = m_map->RaycastVsTile3D(result.m_rayStartPoint, result.m_rayFwdNormal, result.m_rayMaxLength);
								if (!vsTile.m_didImpact)
								{
									m_targetedActor = m_map->m_actors[actorIndex]->m_handle;
								}

							}
						}
					}
				}
			}
		}
		if (GetActor()->m_isDead)
		{
			Possess(ActorHandle::INVALID);
		}
	}
	
}

void AIController::DamagedBy(ActorHandle const& handle)
{
	m_targetedActor = handle;
}

void AIController::QueueActionForBeat(std::string action)
{
	m_queuedActions.push_back(action);
}
