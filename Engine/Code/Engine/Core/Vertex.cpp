#include "Engine/Core/Vertex.hpp"

Vertex::Vertex(Vec3 vecPosition, Rgba8 drawColor, Vec2 uvTexCoord) {
	m_pos = vecPosition;
	m_color = drawColor;
	m_uvTexCoord = uvTexCoord;
}