#include "Engine/Core/HeatMaps.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"

TileHeatMap::TileHeatMap(IntVec2 const& dimensions)
{
	m_dimensions = dimensions;
	m_numTiles = m_dimensions.x * m_dimensions.y;
	m_heatValues = new float[m_numTiles];
	SetAllValues(0.f);
}

TileHeatMap::~TileHeatMap()
{
	delete[] m_heatValues;
	m_heatValues = nullptr;
}

void TileHeatMap::SetAllValues(float newValue)
{
	for (int i = 0; i < m_numTiles; ++i)
	{
		m_heatValues[i] = newValue;
	}
}

float TileHeatMap::GetValueFromHeatMapCoords(IntVec2 valueCoords) const
{
	for (int heatMapY = 0; heatMapY < m_dimensions.y; ++heatMapY)
	{
		for (int heatMapX = 0; heatMapX < m_dimensions.x; ++heatMapX)
		{
			if (heatMapX == valueCoords.x && heatMapY == valueCoords.y)
			{
				int heatValueIndex = (m_dimensions.x * heatMapY) + heatMapX; 
				return m_heatValues[heatValueIndex];
			}
		}
	}
	return -1.f;
}

void TileHeatMap::SetValueForHeatMapCoords(IntVec2 valueCoords, float value)
{
	for (int heatMapY = 0; heatMapY < m_dimensions.y; ++heatMapY)
	{
		for (int heatMapX = 0; heatMapX < m_dimensions.x; ++heatMapX)
		{
			if (heatMapX == valueCoords.x && heatMapY == valueCoords.y)
			{
				int heatValueIndex = (m_dimensions.x * heatMapY) + heatMapX;
				m_heatValues[heatValueIndex] = value;
			}
		}
	}
}

void TileHeatMap::AddValueForHeatMapCoords(IntVec2 valueCoords, float value)
{
	for (int heatMapY = 0; heatMapY < m_dimensions.y; ++heatMapY)
	{
		for (int heatMapX = 0; heatMapX < m_dimensions.x; ++heatMapX)
		{
			if (heatMapX == valueCoords.x && heatMapY == valueCoords.y)
			{
				int heatValueIndex = (m_dimensions.x * heatMapY) + heatMapX;
				m_heatValues[heatValueIndex] += value;
			}
		}
	}
}

void TileHeatMap::AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange, Rgba8 lowColor, Rgba8 highColor, float specialValue, Rgba8 specialColor)
{
	for (int heatMapY = 0; heatMapY < m_dimensions.y; ++heatMapY)
	{
		for (int heatMapX = 0; heatMapX < m_dimensions.x; ++heatMapX)
		{
			IntVec2 tileCoords = IntVec2(heatMapX, heatMapY);
			Vec2 localMins = Vec2(totalBounds.m_mins.x + heatMapX, totalBounds.m_mins.y + heatMapY);
			Vec2 localMaxs = localMins + Vec2(1.f, 1.f);
			float valueAtCoords = GetValueFromHeatMapCoords(tileCoords);
			if (valueAtCoords == specialValue)
			{
				AddVertsForAABB2(verts, localMins, localMaxs, specialColor, AABB2(0.f, 0.f, 1.f, 1.f));
			}
			else
			{
				float lowRgbaToHighRgbaFraction = RangeMapClamped(valueAtCoords, valueRange.m_min, valueRange.m_max, 0.f, 1.f);
				Rgba8 colorToDraw = Interpolate(lowColor, highColor, lowRgbaToHighRgbaFraction);
				AddVertsForAABB2(verts, localMins, localMaxs, colorToDraw, AABB2(0.f, 0.f, 1.f, 1.f));
			}
		}
	}



}
