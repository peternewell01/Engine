#pragma once
#include <vector>
#include "Game/ActorDefinition.hpp"
#include "Game/MapDefinition.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/EventSystem.hpp"

class Tile;
class SpriteSheet;
class Shader;
class Actor;
class Player;
class Game;
class AIController;
class SinistarController;
class IndexBuffer;
class VertexBuffer;
struct IntVec3;
struct RaycastResult3D;
struct ActorHandle;

class Map
{
public:
	Map(MapDefinition const& mapDef, Game* game);
	~Map();

	void UpdateActors();
	void InitializeTiles();
	void InitializeWave();
	void RenderTiles();
	void RenderActors();
	void HandleActorCollision();
	void InitializeActors();
	void InitializePlayers();
	void DebugPossessNextActor();
	void DeleteDeadActors();
	void ResetAITracking();
	void SpawnSinistar();
	void QueueActionForBeat(std::string const& action);
	AIController* GetAIControllerFromHandle(ActorHandle handle);
	Actor* SpawnNewActor(SpawnInfo const& spawnInfo);
	Actor* GetActorByHandle(ActorHandle const& handle) const;
	RaycastResult3D RaycastVsTile3D(Vec3 const& rayStart, Vec3 const& rayFwd, float maxDistance);
	RaycastResult3D RaycastVsActors(Vec3 const& rayStart, Vec3 const& rayFwd, float maxDistance, Actor* actorToIgnore);
	Tile* GetTileAtCoords(IntVec3 const& tileCoords);
	bool IsTileSolid(Tile const& tile);

	static bool Event_FireQueuedActions(EventArgs& args);

public:
	std::vector<Tile*> m_tiles;
	std::vector<AIController*> m_aiControllers;
	IntVec3 m_dimensions;
	SpriteSheet* m_tileTexture = nullptr;
	Shader* m_diffuseShader = nullptr;
	std::vector<Actor*> m_actors;
	Actor* m_testActor = nullptr;
	Game* m_game = nullptr;
	unsigned int m_nextActorUID = 0;
	MapDefinition m_mapDefinition;
	Player* m_currentCam = nullptr;
	std::vector<std::string> m_queuedActions;
	int m_height = 2;
	int m_enemiesToInitializePerWave = 5;
	std::string dialogueToShow = "";
	SinistarController* m_sinistar;
	VertexBuffer* m_tileVBO = nullptr;
	IndexBuffer* m_tileIBO = nullptr;
	int numDemonsAlive = 0;
};