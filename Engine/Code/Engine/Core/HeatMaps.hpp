#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Vertex.hpp"
#include <vector>

class FloatRange;
struct AABB2;

class TileHeatMap
{
public:
	TileHeatMap(IntVec2 const& dimensions);
	~TileHeatMap();

	void SetAllValues(float newValue);
	float GetValueFromHeatMapCoords(IntVec2 valueCoords) const;
	void SetValueForHeatMapCoords(IntVec2 valueCoords, float value);
	void AddValueForHeatMapCoords(IntVec2 valueCoords, float value);
	void AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange, Rgba8 lowColor, Rgba8 highColor, float specialValue, Rgba8 specialColor);

	float* m_heatValues = nullptr;
	int m_numTiles;
	IntVec2 m_dimensions;
};