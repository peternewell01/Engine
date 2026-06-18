#pragma once
#include "Engine/Math/AABB2.hpp"
#include <vector>
#include <string>

class TileDefinition
{
public:
	TileDefinition(bool isSolid, AABB2 const& UVs, std::string const& name);
	~TileDefinition() {};

public:
	bool m_isSolid = true;
	AABB2 m_UVs;
	std::string m_name;

	static std::vector<TileDefinition> s_tileDefs;
};