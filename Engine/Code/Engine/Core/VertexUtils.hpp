#pragma once
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Rgba8.hpp"

#include <vector>

struct Vertex;

struct Vec2;
struct Vec3;
class OBB3;
struct OBB2;
struct Mat44;
struct Vertex_PCUTBN;

void TransformVertexArrayXY3D(int numVerts, Vertex* vertsToTransform, float uniformScale, float rotationDegrees, Vec2 const& xyTranslation);
void TransformVertexArray3D(std::vector<Vertex>& verts, Mat44 const& transform);
void TransformIndexedVertexArray3D(std::vector<Vertex_PCUTBN>& verts, Mat44 const& transform);
AABB2 GetVertexBounds2D(std::vector<Vertex> const& verts);
void AddVertsForCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 32);
void AddVertsForCylinder3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 32);
void AddVertsForCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 32);
void AddVertsForCone3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSides = 32);
void AddVertsForAABB2(std::vector<Vertex>& verts, Vec2 mins, Vec2 maxes, Rgba8 color, AABB2 uvCoords);
void AddVertsForDisc2D(std::vector<Vertex>& verts, Vec2 center, int sides, float radius, Rgba8 color);
void AddVertsForLineSegment(std::vector<Vertex>& verts, Vec2 startingPoint, Vec2 endingPoint, float thicknessRadius, Rgba8 color);
void AddVertsForTriangle2D(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color);
void AddVertsForOBB2(std::vector<Vertex>& verts, OBB2 boundingBox, Rgba8 color);
void AddVertsForSector2D(std::vector<Vertex>& verts, Vec2 sectorTip, Vec2 sectorFwdNormal, int sides, float apertureDegrees, float sectorRadius, Rgba8 color);
void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 m_start, Vec2 m_end, int sides, float m_radius, Rgba8 color);
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 arrowTail, Vec2 arrowTip, float arrowWidth, float lineThickness, Rgba8 color);
void AddVertsForArrow3D(std::vector<Vertex>& verts, Vec3 arrowTail, Vec3 arrowTip, float radius, Rgba8 const& color = Rgba8::White(255), int numSides = 32);

void AddVertsForQuad3D(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForQuad3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForAABB3(std::vector<Vertex>& verts, Vec3 const& mins, Vec3 const& maxs, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForAABB3(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& mins, Vec3 const& maxs, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForSphere(std::vector<Vertex>& verts, Vec3 const& center, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertsForSphere(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& center, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertsForOBB3(std::vector<Vertex>& verts, OBB3 const& boundingBox, Rgba8 color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForOBB3(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, OBB3 const& boundingBox, Rgba8 color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE);
