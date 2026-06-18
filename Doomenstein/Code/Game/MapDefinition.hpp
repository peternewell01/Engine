#pragma once
#include "Game/ActorDefinition.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"

struct SpawnInfo
{
	Vec3 position = Vec3(0.f, 0.f, 0.f);
	Vec3 velocity = Vec3(0.f, 0.f, 0.f);
	EulerAngles orientation;
	ActorDefinition definition;
	bool isStatic = false;
};

enum class MapType
{
	TEST_MAP,
	MP_MAP,
	TEST_CUSTOM,
	ENDLESS_MAP,
	SECRET_MAP,
	NUM,
};

struct MusicData
{
	std::string m_musicIntroPath;
	std::string m_musicLoopPath;
	float m_bpm = 0.f;
	float m_offset = 0.f;
};

class MapDefinition
{
public:
	MapDefinition() {};
	MapDefinition(std::vector<SpawnInfo> const& spawnInfos, SpriteSheet* mapSpriteSheet, std::string const& name, int height, MusicData const& music);
	~MapDefinition() = default;

	static std::vector<MapDefinition> s_mapDefs;

public:
	std::vector<SpawnInfo> m_spawnInfos;
	SpriteSheet* m_mapSpriteSheet;
	std::string m_name;
	int m_height = 0;
	MusicData m_musicData;
};