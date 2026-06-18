#include "Game/Tile.hpp"

Tile::Tile(TileType type, IntVec3 const& tileCoords)
{
	m_tileType = type;
	m_tileCoords = tileCoords;
}
