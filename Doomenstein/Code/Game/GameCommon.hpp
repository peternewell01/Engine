#pragma once
#include "Engine/Core/Engine.hpp"

constexpr float WORLD_SIZE_X =					200.f;
constexpr float WORLD_SIZE_Y =					100.f;
constexpr float WORLD_BOUND_SIZE_X =			500.f;
constexpr float WORLD_BOUND_SIZE_Y =			500.f;
constexpr float WORLD_BOUND_MIN_X =				0.f;
constexpr float WORLD_BOUND_MIN_Y =				0.f;
constexpr float WORLD_CENTER_X =				WORLD_SIZE_X / 2.f;
constexpr float WORLD_CENTER_Y =				WORLD_SIZE_Y / 2.f;
constexpr float SCREEN_SIZE_X =					1600.f;
constexpr float SCREEN_SIZE_Y =					800.f;

constexpr int NUM_VERTS_DEBUG_LINE =			6;
constexpr float DEBUG_LINE_THICKNESS =			0.1f;
constexpr float LIVE_RENDER_OFFSET =			45.f;

struct Vec2;
struct Rgba8;

void DebugDrawLine(Vec2 const& positionA, Vec2 const& positionB, float thicknessRadius, Rgba8 lineColor);
void DebugDrawRing(Vec2 const& center, float radius, float thicknessRadius, Rgba8 lineColor);
void DrawFadedRing(Rgba8 innerColor, Rgba8 outerColor, float innerRadius, float outerRadius, Vec2 center);
void DrawGlow(Vec2 pos, float radius, Rgba8 color, unsigned char alpha);
void AddVertsForSkybox(std::vector<Vertex>& verts, Vec3 const& center, float radius, Rgba8 const& color = Rgba8::White(255), AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);