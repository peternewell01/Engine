#include "Game/TileDefinition.hpp"
#include "Game/Tile.hpp"

std::vector<TileDefinition> TileDefinition::s_tileDefs;

TileDefinition::TileDefinition(bool isSolid, AABB2 const& UVs, std::string const& name)
{
	m_isSolid = isSolid;
	m_name = name;
	m_UVs = UVs;
}
