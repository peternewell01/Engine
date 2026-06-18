#include "Game/Map.hpp"
#include "Game/Tile.hpp"
#include "Game/Actor.hpp"
#include "Game/Player.hpp"
#include "Game/App.hpp"
#include "Game/Game.hpp"
#include "Game/TileDefinition.hpp"
#include "Game/MapDefinition.hpp"
#include "Game/ActorHandle.hpp"
#include "Game/AIController.hpp"
#include "Game/SinistarController.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Timer.hpp"

std::string diffuseShaderSource = R"(struct vs_input_t
{
	float3 modelPosition : POSITION;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
	float3 modelTangent : TANGENT;
	float3 modelBitangent : BITANGENT;
	float3 modelNormal : NORMAL;
};

//------------------------------------------------------------------------------------------------
struct v2p_t
{
	float4 clipPosition : SV_Position;
	float4 color : COLOR;
	float2 uv : TEXCOORD;
	float4 worldTangent : TANGENT;
	float4 worldBitangent : BITANGENT;
	float4 worldNormal : NORMAL;
};

//------------------------------------------------------------------------------------------------
cbuffer LightConstants : register(b1)
{
	float3 SunDirection;
	float SunIntensity;
	float AmbientIntensity;
};

//------------------------------------------------------------------------------------------------
cbuffer CameraConstants : register(b2)
{
	float4x4 WorldToCameraTransform;	// View transform
	float4x4 CameraToRenderTransform;	// Non-standard transform from game to DirectX conventions
	float4x4 RenderToClipTransform;		// Projection transform
};

//------------------------------------------------------------------------------------------------
cbuffer ModelConstants : register(b3)
{
	float4x4 ModelToWorldTransform;		// Model transform
	float4 ModelColor;
};

//------------------------------------------------------------------------------------------------
Texture2D diffuseTexture : register(t0);

//------------------------------------------------------------------------------------------------
SamplerState samplerState : register(s0);

//------------------------------------------------------------------------------------------------
v2p_t VertexMain(vs_input_t input)
{
	float4 modelPosition = float4(input.modelPosition, 1);
	float4 worldPosition = mul(ModelToWorldTransform, modelPosition);
	float4 cameraPosition = mul(WorldToCameraTransform, worldPosition);
	float4 renderPosition = mul(CameraToRenderTransform, cameraPosition);
	float4 clipPosition = mul(RenderToClipTransform, renderPosition);

	float4 worldTangent = mul(ModelToWorldTransform, float4(input.modelNormal, 0.0f));
	float4 worldBitangent = mul(ModelToWorldTransform, float4(input.modelNormal, 0.0f));
	float4 worldNormal = mul(ModelToWorldTransform, float4(input.modelNormal, 0.0f));

	v2p_t v2p;
	v2p.clipPosition = clipPosition;
	v2p.color = input.color;
	v2p.uv = input.uv;
	v2p.worldTangent = worldTangent;
	v2p.worldBitangent = worldBitangent;
	v2p.worldNormal = worldNormal;
	return v2p;
}

//------------------------------------------------------------------------------------------------
float4 PixelMain(v2p_t input) : SV_Target0
{
	float ambient = AmbientIntensity;
	float directional = SunIntensity * saturate(dot(normalize(input.worldNormal.xyz), -SunDirection));
	float4 lightColor = float4((ambient + directional), 1);
	float4 textureColor = diffuseTexture.Sample(samplerState, input.uv);
	float4 vertexColor = input.color;
	float4 modelColor = ModelColor;
	float4 color = lightColor * textureColor * vertexColor * modelColor;
	clip(color.a - 0.01f);
	return color;
})";

Map::Map(MapDefinition const& mapDef, Game* game)
{
	m_mapDefinition = mapDef;
	m_tileTexture = mapDef.m_mapSpriteSheet;
	m_height = m_mapDefinition.m_height;
	m_dimensions = IntVec3(20, 20, m_height);
	
	m_diffuseShader = g_engine->m_renderer->CreateShader("Data/Shaders/Diffuse", VertexType::VERTEX_PCUTBN);
	m_game = game;

	//m_player = new Player(m_game, this);

	SubscribeEventCallbackFunction("Beat", Event_FireQueuedActions);

	m_tileVBO = g_engine->m_renderer->CreateVertexBuffer(sizeof(Vertex_PCUTBN), sizeof(Vertex_PCUTBN));
	m_tileIBO = g_engine->m_renderer->CreateIndexBuffer(sizeof(unsigned int));

	InitializeActors();
	InitializeTiles();
	if (m_mapDefinition.m_name != "SecretMap")
	{
		InitializeWave();
	}
	else
	{
		for (int i = 0; i < 5; ++i)
		{
			QueueActionForBeat("WaitForBeat");
		}
		QueueActionForBeat("Isn't it Funny");
		for (int i = 0; i < 10; ++i)
		{
			QueueActionForBeat("WaitForBeat");
		}
		QueueActionForBeat("More That Things");
		for (int i = 0; i < 13; ++i)
		{
			QueueActionForBeat("WaitForBeat");
		}
		QueueActionForBeat("Coward");
		QueueActionForBeat("WaitForBeat");
		QueueActionForBeat("WaitForBeat");
		QueueActionForBeat("PlaySinistarSound");
		for (int i = 0; i < 5; ++i)
		{
			QueueActionForBeat("WaitForBeat");
		}
		QueueActionForBeat("ClearText");
		for (int i = 0; i < 5; ++i)
		{
			QueueActionForBeat("WaitForBeat");
		}
		QueueActionForBeat("SpawnSinistar");

	}

}

Map::~Map()
{
	m_tiles.clear();
	delete m_tileVBO;
	m_tileVBO = nullptr;

	delete m_tileIBO;
	m_tileIBO = nullptr;

	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		delete m_actors[actorIndex];
		m_actors[actorIndex] = nullptr;
	}
}

void Map::UpdateActors()
{
	
	for (int playerNum = 0; playerNum < (int)m_game->m_players.size(); ++playerNum)
	{
		Vec3 playerPos = m_game->m_players[playerNum]->m_position;
		Mat44 playerTransform = m_game->m_players[playerNum]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
		Vec3 playerFwd = playerTransform.GetIBasis3D();
		Vec3 playerUp = playerTransform.GetKBasis3D();
		m_game->m_players[playerNum]->Update((float)m_game->m_gameClock->GetDeltaSeconds());
		g_engine->m_audioSystem->UpdateListener(playerNum, playerPos, playerFwd, playerUp);
	}

	if (m_sinistar != nullptr)
	{
		m_sinistar->Update();
	}
	

	for (int controllerIndex = 0; controllerIndex < (int)m_aiControllers.size(); ++controllerIndex)
	{
		m_aiControllers[controllerIndex]->Update();
	}

	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		if (m_actors[actorIndex] != nullptr)
		{
			m_actors[actorIndex]->Update();
		}
		
	}

	

	

	DeleteDeadActors();
}

void Map::InitializeTiles()
{
	std::string mapName = "Data/Maps/" + m_mapDefinition.m_name + ".png";
	Image mapImage = Image(mapName.c_str());


	for (int tileZ = 0; tileZ < m_dimensions.z; ++tileZ)
	{
		for (int tileY = 0; tileY < mapImage.GetDimensions().y; ++tileY)
		{
			for (int tileX = 0; tileX < mapImage.GetDimensions().x; ++tileX)
			{
				Rgba8 texelColor = mapImage.GetTexelColor(IntVec2(tileX, tileY));
				if (texelColor.r > texelColor.g && texelColor.g >= texelColor.b)
				{
					float texelAlpha = NormalizeByte(texelColor.a);
					float maxHeight = Interpolate(0.f, (float)m_height, texelAlpha);
					if (tileZ < (int)maxHeight)
					{
						Tile* newTile = new Tile(TileType::INNER_ARENA_WALL, IntVec3(tileX, tileY, tileZ));
						m_tiles.push_back(newTile);
					}
				}
				else if (texelColor.r == texelColor.g && texelColor.g == texelColor.b && texelColor.b > 0)
				{
					float texelAlpha = NormalizeByte(texelColor.a);
					float maxHeight = Interpolate(0.f, (float)m_height, texelAlpha);
					if (tileZ < (int)maxHeight)
					{
						Tile* newTile = new Tile(TileType::WALL, IntVec3(tileX, tileY, tileZ));
						m_tiles.push_back(newTile);
					}
						
					
					
				}
				else if(texelColor.r == 0 && texelColor.g == 0 && texelColor.b == 0)
				{
					if (tileZ == 0)
					{
						Tile* newTile = new Tile(TileType::FLOOR, IntVec3(tileX, tileY, tileZ - 1));
						m_tiles.push_back(newTile);
						newTile = new Tile(TileType::AIR, IntVec3(tileX, tileY, tileZ));
						m_tiles.push_back(newTile);
					}
				}

			}
		}
	}
	
	
	
}

void Map::InitializeWave()
{	
	std::vector<ActorHandle> spawnPoints;
	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		if (m_actors[actorIndex] != nullptr)
		{
			if (m_actors[actorIndex]->m_definition.m_name == "SpawnPoint")
			{
					spawnPoints.push_back(m_actors[actorIndex]->m_handle);
			}
		}
	}

	for (int i = 0; i < m_enemiesToInitializePerWave; ++i)
	{
		

		int randomIndex = m_game->m_rng.RollRandomIntInRange(0, (int)spawnPoints.size() - 1);
		while (randomIndex == 0)
		{
			randomIndex = m_game->m_rng.RollRandomIntInRange(0, (int)spawnPoints.size() - 1);
		}

		SpawnInfo demonSpawn;
		demonSpawn.position = GetActorByHandle(spawnPoints[randomIndex])->m_position;
		demonSpawn.orientation = GetActorByHandle(spawnPoints[randomIndex])->m_orientation;
		demonSpawn.isStatic = false;
		demonSpawn.velocity = Vec3(0.f, 0.f, 0.f);
		demonSpawn.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::DEMON];
		SpawnNewActor(demonSpawn);
	}
}

void Map::RenderActors()
{

	for (int playerNum = 0; playerNum < (int)m_game->m_players.size(); ++playerNum)
	{
		g_engine->m_renderer->BeginCamera(*m_game->m_players[playerNum]->m_playerCam);
		m_currentCam = m_game->m_players[playerNum];
		for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
		{
			if (m_actors[actorIndex] != nullptr && m_actors[actorIndex]->m_definition.m_name != "SpawnPoint")
			{

				if (m_currentCam->m_possessedHandle != ActorHandle::INVALID && m_currentCam->GetActor() == m_actors[actorIndex])
				{
					continue;
				}
				std::vector<Vertex_PCUTBN> actorVerts;
				std::vector<unsigned int> indexes;
				Mat44 playerTransform = Mat44::MakeTranslation3D(m_currentCam->m_playerCam->GetPosition());
				playerTransform.Append(m_currentCam->m_playerCam->GetOrientation().GetAsMatrix_IFwd_JLeft_KUp());
				Mat44 billboard = GetBillboardTransform(m_actors[actorIndex]->m_definition.m_visualData.m_billboardType, playerTransform, m_actors[actorIndex]->m_position, Vec3(1.f, 2.5f, 2.5f));

				int directionIndex = 0;
				float agreement = -1.f;
				Vec3 vecPlayerToActor = m_actors[actorIndex]->m_position - m_currentCam->m_playerCam->GetPosition();
				vecPlayerToActor = vecPlayerToActor.GetNormalized();
				Mat44 rotationMat = m_actors[actorIndex]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
				rotationMat = rotationMat.GetOrthonormalInverse();

				TransformPosition3D(vecPlayerToActor, rotationMat);
				vecPlayerToActor = vecPlayerToActor.GetNormalized();

				for (int animationIndex = 0; animationIndex < (int)m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_animations.size(); ++animationIndex)
				{
					float testDot = DotProduct3D(m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_directions[animationIndex], vecPlayerToActor);

					if (testDot > agreement)
					{
						agreement = testDot;
						directionIndex = animationIndex;
					}
				}

				AABB2 UVs;
				if (!m_actors[actorIndex]->m_isDead)
				{
					if (m_actors[actorIndex]->m_animTimer == nullptr)
					{
						if (m_actors[actorIndex]->m_velocity.GetLength() <= .001f)
						{
							UVs = m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_animations[directionIndex]->GetSpriteDefAtTime(0.f).GetUVs();
						}
						else
						{
							UVs = m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_animations[directionIndex]->GetSpriteDefAtTime((float)m_game->m_gameClock->GetTotalSeconds()).GetUVs();

						}
					}
					else
					{
						UVs = m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_animations[directionIndex]->GetSpriteDefAtTime((float)m_actors[actorIndex]->m_animTimer->GetElapsedTime()).GetUVs();
					}
					
				}
				else
				{
					UVs = m_actors[actorIndex]->m_definition.m_visualData.m_animationGroups[m_actors[actorIndex]->m_currentAnimationGroup].m_animations[directionIndex]->GetSpriteDefAtTime(m_actors[actorIndex]->m_elapsedDeathTime).GetUVs();
				}

				AddVertsForQuad3D(actorVerts, indexes, Vec3(0.f, -m_actors[actorIndex]->m_radius, 0.f), Vec3(0.f, m_actors[actorIndex]->m_radius, 0.f), Vec3(0.f, m_actors[actorIndex]->m_radius, m_actors[actorIndex]->m_height), Vec3(0.f, -m_actors[actorIndex]->m_radius, m_actors[actorIndex]->m_height), m_actors[actorIndex]->m_color, UVs);

				TransformIndexedVertexArray3D(actorVerts, billboard);


				g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
				g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
				g_engine->m_renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);
				g_engine->m_renderer->BindTexture(m_actors[actorIndex]->m_definition.m_visualData.m_texture);
				g_engine->m_renderer->BindShader(m_diffuseShader);
				g_engine->m_renderer->DrawIndexedVertexArray((int)actorVerts.size(), actorVerts.data(), indexes.data(), (int)indexes.size(), m_actors[actorIndex]->m_actorVBO, m_actors[actorIndex]->m_actorIBO);
				g_engine->m_renderer->BindShader(nullptr);
			}
			
		}
		g_engine->m_renderer->EndCamera(*m_game->m_players[playerNum]->m_playerCam);
	}
	
	
}

void Map::HandleActorCollision()
{
	
}

void Map::InitializeActors()
{
	for (int actorIndex = 0; actorIndex < (int)m_mapDefinition.m_spawnInfos.size(); ++actorIndex)
	{
		SpawnNewActor(m_mapDefinition.m_spawnInfos[actorIndex]);
	}
	
}

void Map::InitializePlayers()
{
	std::vector<ActorHandle> spawnPoints;
	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		if (m_actors[actorIndex]->m_definition.m_name == "SpawnPoint")
		{
			spawnPoints.push_back(m_actors[actorIndex]->m_handle);
		}
	}



	for (int playerNum = 0; playerNum < (int)m_game->m_players.size(); ++playerNum)
	{
		
		int randomIndex = 0;

		SpawnInfo playerSpawnInfo;
		playerSpawnInfo.position = m_actors[randomIndex]->m_position;
		playerSpawnInfo.orientation = m_actors[randomIndex]->m_orientation;
		playerSpawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::MARINE];

		Actor* playerActor = SpawnNewActor(playerSpawnInfo);
		m_game->m_players[playerNum]->Possess(playerActor->m_handle);
		playerActor->OnPossessed(m_game->m_players[playerNum]);
		playerActor->isPossessedByPlayer = true;
	}
}

void Map::DebugPossessNextActor()
{
	if ((int)m_game->m_players.size() > 1)
	{
		return;
	}

	int currentPossessedIndex;
	if (m_game->m_players[0]->m_possessedHandle == ActorHandle::INVALID)
	{
		currentPossessedIndex = 0;
	}
	else
	{
		if (m_game->m_players[0]->GetActor() != nullptr)
		{
			Actor* actor = m_game->m_players[0]->GetActor();
			m_game->m_players[0]->GetActor()->isPossessedByPlayer = false;
			m_game->m_players[0]->GetActor()->OnUnPossessed();
			for (int controllerIndex = 0; controllerIndex < (int)m_aiControllers.size(); ++controllerIndex)
			{
				if (m_aiControllers[controllerIndex]->m_possessedHandle == ActorHandle::INVALID)
				{
					if (actor->m_definition.m_name != "Marine" && actor->m_controller == nullptr)
					{
						m_aiControllers[controllerIndex]->Possess(actor->m_handle);
						m_aiControllers[controllerIndex]->GetActor()->OnPossessed(m_aiControllers[controllerIndex]);
					}
				}
			}
		}
		currentPossessedIndex = m_game->m_players[0]->m_possessedHandle.GetIndex();
	}
	
	int indexToPossess = currentPossessedIndex + 1;
	if (indexToPossess >= m_actors.size())
	{
		indexToPossess = 0;
	}
	
	while (m_actors[indexToPossess] == nullptr || !m_actors[indexToPossess]->m_definition.m_canBePossessed)
	{
		indexToPossess++;
		if (indexToPossess >= m_actors.size())
		{
			indexToPossess = 0;
		}
	}

	for (int controllerIndex = 0; controllerIndex < (int)m_aiControllers.size(); ++controllerIndex)
	{
		if (m_aiControllers[controllerIndex]->m_possessedHandle == m_actors[indexToPossess]->m_handle)
		{
			m_aiControllers[controllerIndex]->m_possessedHandle = ActorHandle::INVALID;
		}
	}

	m_game->m_players[0]->Possess(m_actors[indexToPossess]->m_handle);
	m_actors[indexToPossess]->isPossessedByPlayer = true;
	m_actors[indexToPossess]->OnPossessed(m_game->m_players[0]);
}

void Map::DeleteDeadActors()
{
	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		if (m_actors[actorIndex] != nullptr)
		{
			if (m_actors[actorIndex]->m_isDead && m_actors[actorIndex]->m_elapsedDeathTime >= m_actors[actorIndex]->m_corpseLifetime)
			{
				if (m_actors[actorIndex]->m_controller != nullptr)
				{
					m_actors[actorIndex]->m_controller->Possess(ActorHandle::INVALID);
				}
				bool playerDead = false;
				bool sinistarDead = false;
				if (m_actors[actorIndex]->m_definition.m_name == "Marine")
				{
					playerDead = true;
				}
				if (m_actors[actorIndex]->m_definition.m_name == "Sinistar")
				{
					sinistarDead = true;
				}
				if (m_actors[actorIndex]->m_definition.m_name == "Demon")
				{
					numDemonsAlive--;
				}
				ResetAITracking();
				delete m_actors[actorIndex];
				m_actors[actorIndex] = nullptr;

				if (playerDead || sinistarDead)
				{
// 					if (m_game->m_isEndlessMode)
// 					{
// 						for (int playerNum = 0; playerNum < (int)m_game->m_players.size(); ++playerNum)
// 						{
// 							if (m_game->m_players[playerNum]->m_possessedHandle == ActorHandle::INVALID)
// 							{
// 								std::vector<ActorHandle> spawnPoints;
// 								for (int spawnIndex = 0; spawnIndex < (int)m_actors.size(); ++spawnIndex)
// 								{
// 									if (m_actors[spawnIndex] != nullptr)
// 									{
// 										if (m_actors[spawnIndex]->m_definition.m_name == "SpawnPoint")
// 										{
// 											spawnPoints.push_back(m_actors[spawnIndex]->m_handle);
// 										}
// 									}
// 
// 								}
// 
// 								int randomIndex = m_game->m_rng.RollRandomIntInRange(0, (int)spawnPoints.size() - 1);
// 
// 								SpawnInfo playerSpawnInfo;
// 								playerSpawnInfo.position = m_actors[randomIndex]->m_position;
// 								playerSpawnInfo.orientation = m_actors[randomIndex]->m_orientation;
// 								playerSpawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::MARINE];
// 
// 								Actor* newPlayer = SpawnNewActor(playerSpawnInfo);
// 
// 								m_game->m_players[playerNum]->Possess(newPlayer->m_handle);
// 								newPlayer->OnPossessed(m_game->m_players[playerNum]);
// 								newPlayer->isPossessedByPlayer = true;
// 							}
// 						}
// 					}
// 					else
// 					{
						m_game->m_nextState = VICTORY_SCREEN;
//					}
				}

			}
		}
	}

	if (m_mapDefinition.m_name != "SecretMap")
	{
		bool demonStillAlive = false;
		for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
		{
			if (m_actors[actorIndex] != nullptr)
			{
				if (m_actors[actorIndex]->m_definition.m_name == "Demon")
				{
					demonStillAlive = true;
				}
			}
		}

		if (!demonStillAlive)
		{
			m_enemiesToInitializePerWave++;
			InitializeWave();
		}
	}
}

void Map::ResetAITracking()
{
	for (int controllerIndex = 0; controllerIndex < (int)m_aiControllers.size(); ++controllerIndex)
	{
		if (m_aiControllers[controllerIndex]->m_possessedHandle != ActorHandle::INVALID)
		{
			if (m_aiControllers[controllerIndex]->GetActor()->m_isDead)
			{
				m_aiControllers[controllerIndex]->m_targetedActor = ActorHandle::INVALID;
			}
		}
	}
}

void Map::SpawnSinistar()
{
	m_game->m_sinistarSpawned = true;
	SpawnInfo spawnInfo;
	spawnInfo.position = Vec3(18.f, 18.f, 0.f);
	spawnInfo.orientation = EulerAngles(0.f, 0.f, 0.f);
	spawnInfo.isStatic = false;
	spawnInfo.velocity = Vec3(0.f, 0.f, 0.f);
	spawnInfo.definition = ActorDefinition::s_actorDefs[(int)ActorTypes::SINISTAR];
	SpawnNewActor(spawnInfo);
	m_game->m_gameClock->Unpause();
}

void Map::QueueActionForBeat(std::string const& action)
{
	m_queuedActions.push_back(action);
}

AIController* Map::GetAIControllerFromHandle(ActorHandle handle)
{
	for (int controllerIndex = 0; controllerIndex < (int)m_aiControllers.size(); ++controllerIndex)
	{
		if (m_aiControllers[controllerIndex]->m_possessedHandle != ActorHandle::INVALID)
		{
			if (m_aiControllers[controllerIndex]->m_possessedHandle == handle)
			{
				return m_aiControllers[controllerIndex];
			}
		}
	}
	return nullptr;
}

Actor* Map::SpawnNewActor(SpawnInfo const& spawnInfo)
{
	int index = 0;
	if (m_actors.size() != 0)
	{
		bool foundEmptyIndex = false;
		for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
		{
			if (m_actors[actorIndex] == nullptr)
			{
				index = actorIndex;
				foundEmptyIndex = true;
			}
		}

		if (!foundEmptyIndex)
		{
			index = (int)m_actors.size();
		}
	}
	
	ActorHandle handle = ActorHandle(m_nextActorUID, index);
	ActorDefinition definition = spawnInfo.definition;
	Rgba8 color = Rgba8::White(255);
	Actor* newActor = new Actor(this, spawnInfo.position, spawnInfo.orientation, color, spawnInfo.definition.m_collisionData.m_physicsHeight, spawnInfo.definition.m_collisionData.m_physicsRadius, spawnInfo.isStatic, handle, definition);
	if (index == (int)m_actors.size())
	{
		m_actors.push_back(newActor);
	}
	else
	{
		m_actors[index] = newActor;
	}
	
	if (newActor->m_definition.m_name == "Demon")
	{
		AIController* controller = new AIController(this);
		m_aiControllers.push_back(controller);
		controller->Possess(newActor->m_handle);
		newActor->OnPossessed(controller);
		numDemonsAlive++;
	}
	if (newActor->m_definition.m_name == "Sinistar")
	{
		SinistarController* controller = new SinistarController(this);
		m_sinistar = controller;
		controller->Possess(newActor->m_handle);
		newActor->OnPossessed(controller);
		
	}
	m_nextActorUID++;
	if (m_nextActorUID % ActorHandle::MAX_ACTOR_UID == 0)
	{
		m_nextActorUID = 0;
	}
	return newActor;
}

Actor* Map::GetActorByHandle(ActorHandle const& handle) const
{
	int index = handle.GetIndex();
	return m_actors[index];
}

void Map::RenderTiles()
{
	for (int playerNum = 0; playerNum < (int)m_game->m_players.size(); ++playerNum)
	{
		g_engine->m_renderer->BeginCamera(*m_game->m_players[playerNum]->m_playerCam);
		m_currentCam = m_game->m_players[playerNum];

		std::vector<Vertex> skyboxVerts;
		AddVertsForSkybox(skyboxVerts, Vec3((float)m_dimensions.x * .5f, (float)m_dimensions.y * .5f, 0.f), (float)m_height + 60.f);
		
		TransformVertexArray3D(skyboxVerts, Mat44::MakeYRotationDegrees(90.f));

		g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
		if (m_mapDefinition.m_name != "SecretMap" || m_game->m_sinistarSpawned)
		{
			g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/DoomSkybox.png"));
		}
		else
		{
			g_engine->m_renderer->BindTexture(g_engine->m_renderer->CreateOrGetTextureFromFile("Data/Images/LightSkybox.jpg"));
		}
		g_engine->m_renderer->DrawVertexArray((int)skyboxVerts.size(), skyboxVerts.data());
		g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);

		std::vector<Vertex_PCUTBN> tileVerts;
		std::vector<unsigned int> tileIndices;
		for (int tileIndex = 0; tileIndex < (int)m_tiles.size(); ++tileIndex)
		{
			Tile currentTile = *m_tiles[tileIndex];
			if (currentTile.m_tileType != TileType::AIR)
			{
				Vec3 floatCoords;
				floatCoords.x = static_cast<float>(currentTile.m_tileCoords.x);
				floatCoords.y = static_cast<float>(currentTile.m_tileCoords.y);
				floatCoords.z = static_cast<float>(currentTile.m_tileCoords.z);

				AABB2 tileUVs = TileDefinition::s_tileDefs[(int)currentTile.m_tileType].m_UVs;
				Vec3 mins;
				Vec3 maxs;
				switch (currentTile.m_tileType)
				{
				case TileType::FLOOR:
					mins = Vec3(floatCoords.x, floatCoords.y, floatCoords.z);
					maxs = Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z + 1.f);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(mins.x, mins.y, maxs.z), Vec3(maxs.x, mins.y, maxs.z), Vec3(maxs.x, maxs.y, maxs.z), Vec3(mins.x, maxs.y, maxs.z), Rgba8::White(255), tileUVs);
					break;

				case TileType::CEILING:
					mins = Vec3(floatCoords.x, floatCoords.y, floatCoords.z);
					maxs = Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(mins.x, maxs.y, mins.z), Vec3(maxs.x, maxs.y, mins.z), Vec3(maxs.x, mins.y, mins.z), Vec3(mins.x, mins.y, mins.z), Rgba8::White(255), tileUVs);
					break;

				case TileType::WALL:
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z + 1.f), Vec3(floatCoords.x, floatCoords.y, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z + 1.f), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z + 1.f), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y, floatCoords.z), Vec3(floatCoords.x, floatCoords.y, floatCoords.z + 1.f), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					break;

				case TileType::INNER_ARENA_WALL:
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z + 1.f), Vec3(floatCoords.x, floatCoords.y, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z + 1.f), Vec3(floatCoords.x + 1.f, floatCoords.y, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z + 1.f), Vec3(floatCoords.x + 1.f, floatCoords.y + 1.f, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);
					AddVertsForQuad3D(tileVerts, tileIndices, Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z), Vec3(floatCoords.x, floatCoords.y, floatCoords.z), Vec3(floatCoords.x, floatCoords.y, floatCoords.z + 1.f), Vec3(floatCoords.x, floatCoords.y + 1.f, floatCoords.z + 1.f), Rgba8::White(255), tileUVs);

				}
			}

		}

		g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
		g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
		g_engine->m_renderer->BindShader(m_diffuseShader);

		g_engine->m_renderer->BindTexture(&m_tileTexture->GetTexture());
		g_engine->m_renderer->DrawIndexedVertexArray((int)tileVerts.size(), tileVerts.data(), tileIndices.data(), (int)tileIndices.size(), m_tileVBO, m_tileIBO);
		g_engine->m_renderer->BindShader(nullptr);
		g_engine->m_renderer->BindVertexBuffer(g_engine->m_renderer->GetDefaultIVBO());

		g_engine->m_renderer->EndCamera(*m_game->m_players[playerNum]->m_playerCam);
	}
}

RaycastResult3D Map::RaycastVsTile3D(Vec3 const& rayStart, Vec3 const& rayFwd, float maxDistance)
{
	RaycastResult3D result;
	result.m_didImpact = false;
	result.m_rayFwdNormal = rayFwd.GetNormalized();
	result.m_rayMaxLength = maxDistance;
	result.m_rayStartPoint = rayStart;

	int tileX = RoundDownToInt(rayStart.x);
	int tileY = RoundDownToInt(rayStart.y);
	int tileZ = RoundDownToInt(rayStart.z);

	Tile* startingTile = GetTileAtCoords(IntVec3(tileX, tileY, tileZ));

	if (startingTile != nullptr && IsTileSolid(*startingTile))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -result.m_rayFwdNormal;
		return result;
	}

	float fwdDistPerXCrossing = static_cast<float>(1.f / abs((double)result.m_rayFwdNormal.x));
	int tileStepDirectionX;
	if (result.m_rayFwdNormal.x < 0.f)
	{
		tileStepDirectionX = -1;
	}
	else
	{
		tileStepDirectionX = 1;
	}
	
	float fwdDistPerYCrossing = static_cast<float>(1.0 / abs((double)result.m_rayFwdNormal.y));
	int tileStepDirectionY;
	if (result.m_rayFwdNormal.y < 0.f)
	{
		tileStepDirectionY = -1;
	}
	else
	{
		tileStepDirectionY = 1;
	}

	float fwdDistPerZCrossing = static_cast<float>(1.f / abs((double)result.m_rayFwdNormal.z));
	int tileStepDirectionZ;
	if (result.m_rayFwdNormal.z < 0.f)
	{
		tileStepDirectionZ = -1;
	}
	else
	{
		tileStepDirectionZ = 1;
	}

	int xAtFirstXCrossing = tileX + (tileStepDirectionX + 1) / 2;
	int yAtFirstYCrossing = tileY + (tileStepDirectionY + 1) / 2;
	int zAtFirstZCrossing = tileZ + (tileStepDirectionZ + 1) / 2;

	float xDistToFirstXCrossing = xAtFirstXCrossing - rayStart.x;
	float yDistToFirstYCrossing = yAtFirstYCrossing - rayStart.y;
	float zDistToFirstZCrossing = zAtFirstZCrossing - rayStart.z;

	float fwdDistAtNextXCrossing = fabsf(xDistToFirstXCrossing) * fwdDistPerXCrossing;
	float fwdDistAtNextYCrossing = fabsf(yDistToFirstYCrossing) * fwdDistPerYCrossing;
	float fwdDistAtNextZCrossing = fabsf(zDistToFirstZCrossing) * fwdDistPerZCrossing;

	while (!result.m_didImpact || fwdDistAtNextXCrossing < maxDistance || fwdDistAtNextYCrossing < maxDistance || fwdDistAtNextZCrossing < maxDistance)
	{
		float lowestDist = 99999.f;
		if (fwdDistAtNextXCrossing < lowestDist)
		{
			lowestDist = fwdDistAtNextXCrossing;
		}
		if (fwdDistAtNextYCrossing < lowestDist)
		{
			lowestDist = fwdDistAtNextYCrossing;
		}
		if (fwdDistAtNextZCrossing < lowestDist)
		{
			lowestDist = fwdDistAtNextZCrossing;
		}

		if (lowestDist == fwdDistAtNextXCrossing)
		{
			if (fwdDistAtNextXCrossing > maxDistance)
			{
				result.m_didImpact = false;
				result.m_impactDist = -1.f;
				result.m_impactPos = rayStart;
				result.m_impactNormal = result.m_rayFwdNormal;
				break;
			}
			tileX += tileStepDirectionX;
			startingTile = GetTileAtCoords(IntVec3(tileX, tileY, tileZ));

			if (startingTile != nullptr && IsTileSolid(*startingTile))
			{
				result.m_didImpact = true;
				result.m_impactDist = fwdDistAtNextXCrossing;
				result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
				result.m_impactNormal = Vec3(static_cast<float>(-tileStepDirectionX), 0.f, 0.f);
				return result;
			}

			fwdDistAtNextXCrossing += fwdDistPerXCrossing;
		}

		else if (lowestDist == fwdDistAtNextYCrossing)
		{
			if (fwdDistAtNextYCrossing > maxDistance)
			{
				result.m_didImpact = false;
				result.m_impactDist = -1.f;
				result.m_impactPos = rayStart;
				result.m_impactNormal = result.m_rayFwdNormal;
				break;
			}
			tileY += tileStepDirectionY;
			startingTile = GetTileAtCoords(IntVec3(tileX, tileY, tileZ));

			if (startingTile != nullptr && IsTileSolid(*startingTile))
			{
				result.m_didImpact = true;
				result.m_impactDist = fwdDistAtNextYCrossing;
				result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
				result.m_impactNormal = Vec3(0.f, static_cast<float>(-tileStepDirectionY), 0.f);
				return result;
			}

			fwdDistAtNextYCrossing += fwdDistPerYCrossing;
		}
		else if (lowestDist == fwdDistAtNextZCrossing)
		{
			if (fwdDistAtNextZCrossing > maxDistance)
			{
				result.m_didImpact = false;
				result.m_impactDist = -1.f;
				result.m_impactPos = rayStart;
				result.m_impactNormal = result.m_rayFwdNormal;
				break;
			}
			tileZ += tileStepDirectionZ;
			startingTile = GetTileAtCoords(IntVec3(tileX, tileY, tileZ));

			if (startingTile != nullptr && startingTile->m_tileType == TileType::CEILING)
			{
				result.m_didImpact = true;
				result.m_impactDist = fwdDistAtNextZCrossing;
				result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
				result.m_impactNormal = Vec3(0.f, 0.f, static_cast<float>(-tileStepDirectionZ));
				return result;
			}
			if (startingTile != nullptr && startingTile->m_tileType == TileType::FLOOR)
			{
				result.m_didImpact = true;
				result.m_impactDist = fwdDistAtNextZCrossing;
				result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
				result.m_impactNormal = Vec3(0.f, 0.f, static_cast<float>(-tileStepDirectionZ));
				return result;
			}

			fwdDistAtNextZCrossing += fwdDistPerZCrossing;
		}
	}


	return result;
}

RaycastResult3D Map::RaycastVsActors(Vec3 const& rayStart, Vec3 const& rayFwd, float maxDistance, Actor* actorToIgnore)
{
	RaycastResult3D tempResult;
	RaycastResult3D resultToCompare;
	for (int actorIndex = 0; actorIndex < (int)m_actors.size(); ++actorIndex)
	{
		if (m_actors[actorIndex] != nullptr)
		{
			if (m_actors[actorIndex] != actorToIgnore && !m_actors[actorIndex]->m_isDead)
			{
				tempResult = RaycastVsZCylinder3D(rayStart, rayStart + (rayFwd.GetNormalized() * maxDistance), m_actors[actorIndex]->m_radius, m_actors[actorIndex]->m_position, m_actors[actorIndex]->m_height);
				if (tempResult.m_didImpact)
				{
					if (tempResult.m_impactDist < resultToCompare.m_impactDist)
					{
						resultToCompare = tempResult;
					}
					else
					{
						if (resultToCompare.m_didImpact)
						{
							tempResult = resultToCompare;
						}
						else
						{
							resultToCompare = tempResult;
						}

					}

				}
				else
				{
					if (!resultToCompare.m_didImpact)
					{
						resultToCompare = tempResult;
					}
					else
					{
						tempResult = resultToCompare;
					}

				}
			}
		}
	}
	return tempResult;
}

Tile* Map::GetTileAtCoords(IntVec3 const& tileCoords)
{
	Tile* tile = nullptr;
	for (int tileIndex = 0; tileIndex < (int)m_tiles.size(); ++tileIndex)
	{
		if (m_tiles[tileIndex]->m_tileCoords == tileCoords)
		{
			tile = m_tiles[tileIndex];
		}
	}
	return tile;
}

bool Map::IsTileSolid(Tile const& tile)
{
	if (TileDefinition::s_tileDefs[(int)tile.m_tileType].m_isSolid)
	{
		return true;
	}
	else
	{
		return false;
	}
	
}

bool Map::Event_FireQueuedActions([[maybe_unused]] EventArgs& args)
{
	for (int playerNum = 0; playerNum < (int)g_theApp->m_game->m_players.size(); ++playerNum)
	{
		g_theApp->m_game->m_players[playerNum]->m_shotThisBeat = false;
		if ((int)g_theApp->m_game->m_players[playerNum]->m_queuedActions.size() > 0)
		{
			std::string& action = g_theApp->m_game->m_players[playerNum]->m_queuedActions[0];
			for (int actionIndex = 0; actionIndex < (int)g_theApp->m_game->m_players[playerNum]->m_queuedActions.size(); ++actionIndex)
			{
				std::string& compareAction = g_theApp->m_game->m_players[playerNum]->m_queuedActions[actionIndex];
				if (compareAction != action && compareAction == "GloryKill")
				{
					std::string temp = action;
					action = compareAction;
					compareAction = temp;
				}
			}
			if (action == "Fire")
			{
				Vec3 position = g_theApp->m_game->m_players[playerNum]->m_position;
				Mat44 orientMat = g_theApp->m_game->m_players[playerNum]->m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
				g_theApp->m_game->m_players[playerNum]->GetActor()->m_currentWeapon.Fire(position, orientMat.GetIBasis3D().GetNormalized());
				g_theApp->m_game->m_players[playerNum]->m_queuedActions.erase(g_theApp->m_game->m_players[playerNum]->m_queuedActions.begin());
				int attackIndex = g_theApp->m_game->m_players[playerNum]->attackIndex;
				if (attackIndex == 1)
				{
					g_theApp->m_game->m_players[playerNum]->attackIndex = 2;
				}
				if (attackIndex == 2)
				{
					g_theApp->m_game->m_players[playerNum]->attackIndex = 1;
				}
				g_theApp->m_game->m_players[playerNum]->score += 700;
				continue;
			}
			if (action == "GloryKill")
			{
				g_theApp->m_game->m_players[playerNum]->GloryKill();
				g_theApp->m_game->m_players[playerNum]->m_queuedActions.erase(g_theApp->m_game->m_players[playerNum]->m_queuedActions.begin());
				continue;
			}
			if (action == "Rage")
			{
				g_theApp->m_game->m_players[playerNum]->Rage();
				g_theApp->m_game->m_players[playerNum]->m_queuedActions.erase(g_theApp->m_game->m_players[playerNum]->m_queuedActions.begin());
				continue;
			}
		}
	}

	for (int controllerIndex = 0; controllerIndex < (int)g_theApp->m_game->m_currentMap->m_aiControllers.size(); ++controllerIndex)
	{
		if ((int)g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->m_queuedActions.size() > 0)
		{
			std::string& action = g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->m_queuedActions[0];
			if (action == "Fire")
			{
				if (g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->m_possessedHandle != ActorHandle::INVALID)
				{
					Vec3 position = g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->GetActor()->m_position;
					Mat44 orientMat = g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->GetActor()->m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
					g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->GetActor()->m_currentWeapon.Fire(position, orientMat.GetIBasis3D().GetNormalized());
					g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_aiControllers[controllerIndex]->m_queuedActions.begin());
					continue;
				}
			}
		}
	}

	for (int actorIndex = 0; actorIndex < (int)g_theApp->m_game->m_currentMap->m_actors.size(); ++actorIndex)
	{
		if (g_theApp->m_game->m_currentMap->m_actors[actorIndex] != nullptr)
		{
			if ((int)g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_queuedActions.size() > 0)
			{
				std::string& action = g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_queuedActions[0];
				if (action == "GloryDie")
				{
					g_theApp->m_game->m_currentMap->m_actors[actorIndex]->GloryDie();
					g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_queuedActions.clear();
					continue;
				}
				if (action == "ReleaseView")
				{
					g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_isPerformingGlorykill = false;
					g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_actors[actorIndex]->m_queuedActions.begin());
					continue;
				}
			}
		}
	}

	if ((int)g_theApp->m_game->m_currentMap->m_queuedActions.size() > 0)
	{
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "WaitForBeat")
		{
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
			
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "Isn't it Funny")
		{
			g_theApp->m_game->m_currentMap->dialogueToShow = "Isn't it funny...";
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "More That Things")
		{
			g_theApp->m_game->m_currentMap->dialogueToShow = "That the more things change...the more they stay the same?";
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "Coward")
		{
			g_theApp->m_game->m_currentMap->dialogueToShow = "...COWARD";
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "PlaySinistarSound")
		{
			SoundID testSinistarSound = g_engine->m_audioSystem->CreateOrGetSound("Data/Audio/IAmSinistarEcho.mp3");
			g_engine->m_audioSystem->StartSound(testSinistarSound, false, .5f);
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "ClearText")
		{
			g_theApp->m_game->m_currentMap->dialogueToShow = "";
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
		if (g_theApp->m_game->m_currentMap->m_queuedActions[0] == "SpawnSinistar")
		{
			g_theApp->m_game->m_currentMap->SpawnSinistar();
			g_theApp->m_game->m_currentMap->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_queuedActions.begin());
		}
	}

	if (g_theApp->m_game->m_currentMap->m_sinistar != nullptr)
	{
		if ((int)g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.size() > 0)
		{
			std::string action = g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions[0];
			if (action == "WaitForBeat")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
			if (action == "PopulateStrikes")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->PopulateStrikePositions();
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
			if (action == "TriggerStrikes")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->TriggerStrikes();
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
			if (action == "CallRing")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->CallRing();
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
			if (action == "CallFriends")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->CallFriends();
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
			if (action == "Roar")
			{
				g_theApp->m_game->m_currentMap->m_sinistar->Roar();
				g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.erase(g_theApp->m_game->m_currentMap->m_sinistar->m_queuedActions.begin());
			}
		}
	}
	
	return true;
}
