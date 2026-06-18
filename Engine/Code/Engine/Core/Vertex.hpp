#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Core/Rgba8.hpp"


struct Vertex
{
public:
	Vec3 m_pos;
	Rgba8 m_color;
	Vec2 m_uvTexCoord;
public:
	Vertex() {}
	Vertex(Vec3 vecPosition, Rgba8 drawColor, Vec2 uvTexCoord);
	~Vertex() {}
};
