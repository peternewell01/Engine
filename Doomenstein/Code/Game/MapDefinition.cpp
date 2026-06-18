#include "Game/MapDefinition.hpp"

std::vector<MapDefinition> MapDefinition::s_mapDefs;

MapDefinition::MapDefinition(std::vector<SpawnInfo> const& spawnInfos, SpriteSheet* mapSpriteSheet, std::string const& name, int height, MusicData const& music)
{
	m_spawnInfos = spawnInfos;
	m_mapSpriteSheet = mapSpriteSheet;
	m_name = name;
	m_height = height;
	m_musicData = music;
}
