#pragma once
#include "Engine/Math/IntVec3.hpp"

enum class TileType
{
	WALL,
	FLOOR,
	CEILING,
	AIR,
	INNER_ARENA_WALL,
	NUM
};


class Tile
{
public:
	Tile(TileType type, IntVec3 const& tileCoords);
	~Tile() {};

public:
	TileType m_tileType;
	IntVec3 m_tileCoords;
};