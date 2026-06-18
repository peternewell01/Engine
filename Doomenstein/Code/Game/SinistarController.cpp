#include "Game/Map.hpp"
#include "Game/Game.hpp"
#include "Game/Player.hpp"
#include "Game/Actor.hpp"
#include "Game/SinistarController.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"

SinistarController::SinistarController(Map* theMap)
				  :Controller(theMap)
{
	m_targetedActor = m_map->m_game->m_players[0]->m_possessedHandle;
	m_possessedHandle = ActorHandle::INVALID;

	attackTimer = new Timer(2.f, m_map->m_game->m_gameClock);
	attackTimer->Start();
}

void SinistarController::Update()
{
	
	if (m_possessedHandle != ActorHandle::INVALID)
	{
		if (m_targetedActor != ActorHandle::INVALID)
		{
			if (!attackTimer->IsStopped() && attackTimer->HasPeriodElapsed())
			{
				attackTimer->Stop();

				int randomAttack = m_map->m_game->m_rng.RollRandomIntInRange(1, 3);

				

				if (randomAttack == 1)
				{
					QueueActionForBeat("PopulateStrikes");
					QueueActionForBeat("WaitForBeat");
					QueueActionForBeat("WaitForBeat");
					QueueActionForBeat("WaitForBeat");
					QueueActionForBeat("WaitForBeat");
					QueueActionForBeat("WaitForBeat");
					QueueActionForBeat("TriggerStrikes");
				}

				else if(randomAttack == 2)
				{
					QueueActionForBeat("CallRing");
				}


				else if (randomAttack == 3)
				{
					if (m_map->numDemonsAlive < 1)
					{
						QueueActionForBeat("CallFriends");
					}
					else
					{
						QueueActionForBeat("Roar");
					}
					
				}
			}
		}
	}	
}

void SinistarController::Render() const
{
	g_engine->m_renderer->BeginCamera(*m_map->m_game->m_players[0]->m_playerCam);
	
	std::vector<Vertex> warningVerts;
	
	for (int pointIndex = 0; pointIndex < (int)m_positionsToStrike.size(); ++pointIndex)
	{
		AddVertsForCylinder3D(warningVerts, m_positionsToStrike[pointIndex], m_positionsToStrike[pointIndex] + Vec3(0.f, 0.f, .1f), .5f, Rgba8::Red(255), AABB2::ZERO_TO_ONE, 16);
	}

	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray((int)warningVerts.size(), warningVerts.data());

	g_engine->m_renderer->EndCamera(*m_map->m_game->m_players[0]->m_playerCam);
}

void SinistarController::CallLightning(Vec3 const& pos)
{
	SpawnInfo spawnInfo;
	spawnInfo.position = pos;
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::LIGHTNING_BOLT];
	spawnInfo.isStatic = false;
	m_map->SpawnNewActor(spawnInfo);
}

void SinistarController::CallFriends()
{
	SpawnInfo spawnInfo;
	spawnInfo.position = GetActor()->m_position + Vec3(5.f, 0.f, 0.f);
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];
	spawnInfo.isStatic = false;
	Actor* projectile = m_map->SpawnNewActor(spawnInfo);

	spawnInfo;
	spawnInfo.position = GetActor()->m_position + Vec3(-5.f, 0.f, 0.f);
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];
	spawnInfo.isStatic = false;
	projectile = m_map->SpawnNewActor(spawnInfo);

	spawnInfo;
	spawnInfo.position = GetActor()->m_position + Vec3(0.f, 5.f, 0.f);
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];
	spawnInfo.isStatic = false;
	projectile = m_map->SpawnNewActor(spawnInfo);

	spawnInfo;
	spawnInfo.position = GetActor()->m_position + Vec3(0.f, 10.f, 0.f);
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];
	spawnInfo.isStatic = false;
	projectile = m_map->SpawnNewActor(spawnInfo);

	GetActor()->PlayAnimation("Attack");
	attackTimer->Start();
}

void SinistarController::CallRing()
{
	if (m_possessedHandle != ActorHandle::INVALID)
	{
		
		SpawnInfo spawnInfo;
		spawnInfo.position = GetActor()->m_position;
		spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::PLASMA_PROJECTILE];
		spawnInfo.isStatic = false;
		float degreesPerTurn = 360.f / 32.f;
		for (int projectileIndex = 0; projectileIndex < 32; ++projectileIndex)
		{
			Actor* projectile = m_map->SpawnNewActor(spawnInfo);
			projectile->m_velocity = Vec3::MakeFromPolarDegrees(0.f, degreesPerTurn * projectileIndex) * 5.f;
			
		}
		GetActor()->PlayAnimation("Attack");
		
	}
	
	attackTimer->Start();
}

void SinistarController::Roar()
{
	GetActor()->PlayAnimation("Attack");
	SoundID roar = g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/SinistarRoar.mp3", AudioPlayMode::MODE_3D);
	g_engine->m_audioSystem->StartSoundAt(roar, GetActor()->m_position, false, 1.f);
	attackTimer->Start();
}

void SinistarController::QueueActionForBeat(std::string const& action)
{
	m_queuedActions.push_back(action);
}

void SinistarController::PopulateStrikePositions()
{
	Vec3 pos1 = m_map->m_game->m_players[0]->m_position;
	pos1.z = .01f;
	Vec3 pos2 = m_map->m_game->m_players[0]->m_position + Vec3(2.f, 0.f, 0.f);
	pos2.z = .01f;
	Vec3 pos3 = m_map->m_game->m_players[0]->m_position + Vec3(0.f, 2.f, 0.f);
	pos3.z = .01f;
	Vec3 pos4 = m_map->m_game->m_players[0]->m_position + Vec3(-2.f, 0.f, 0.f);
	pos4.z = .01f;
	Vec3 pos5 = m_map->m_game->m_players[0]->m_position + Vec3(0.f, -2.f, 0.f);
	pos5.z = .01f;

	m_positionsToStrike.push_back(pos1);
	m_positionsToStrike.push_back(pos2);
	m_positionsToStrike.push_back(pos3);
	m_positionsToStrike.push_back(pos4);
	m_positionsToStrike.push_back(pos5);
}

void SinistarController::TriggerStrikes()
{
	for (int pointIndex = 0; pointIndex < (int)m_positionsToStrike.size(); ++pointIndex)
	{
		CallLightning(m_positionsToStrike[pointIndex]);
	}
	m_positionsToStrike.clear();
	attackTimer->Start();
	SoundID roar = g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/Lightning.mp3", AudioPlayMode::MODE_3D);
	g_engine->m_audioSystem->StartSoundAt(roar, GetActor()->m_position, false, 2.f);
}

