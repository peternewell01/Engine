#include "Game/GameCommon.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"

void DebugDrawLine(Vec2 const& positionA, Vec2 const& positionB, float thicknessRadius, Rgba8 lineColor)
{
	Vec2 displacementVector = positionB - positionA;
	Vec2 thicknessVector = displacementVector.GetNormalized();
	thicknessVector *= thicknessRadius;
	Vec2 LeftEndVert = positionB + thicknessVector + thicknessVector.GetRotatedBy90Degrees();
	Vec2 RightEndVert = positionB + thicknessVector + thicknessVector.GetRotatedByMinus90Degrees();
	Vec2 LeftStartVert = positionA + thicknessVector.GetRotatedBy90Degrees() + thicknessVector;
	Vec2 RightStartVert = positionA + thicknessVector.GetRotatedByMinus90Degrees() + thicknessVector;

	Vertex debugVerts[NUM_VERTS_DEBUG_LINE] = {};

	debugVerts[0].m_pos = Vec3(LeftEndVert.x, LeftEndVert.y, 0);
	debugVerts[1].m_pos = Vec3(LeftStartVert.x, LeftStartVert.y, 0);
	debugVerts[2].m_pos = Vec3(RightEndVert.x, RightEndVert.y, 0);

	debugVerts[3].m_pos = Vec3(LeftStartVert.x, LeftStartVert.y, 0);
	debugVerts[4].m_pos = Vec3(RightStartVert.x, RightStartVert.y, 0);
	debugVerts[5].m_pos = Vec3(RightEndVert.x, RightEndVert.y, 0);

	for (int vertIndex = 0; vertIndex < NUM_VERTS_DEBUG_LINE; vertIndex++)
	{
		debugVerts[vertIndex].m_color = lineColor;
		debugVerts[vertIndex].m_uvTexCoord = Vec2(0.f,0.f);
	}

	g_engine->m_renderer->DrawVertexArray(NUM_VERTS_DEBUG_LINE, debugVerts);
}

void DebugDrawRing(Vec2 const& center, float radius, float thicknessRadius, Rgba8 lineColor)
{
	float halfThickness = thicknessRadius * .5f;
	float innerRadius = radius - halfThickness;
	float outerRadius = radius + halfThickness;
	constexpr int NUM_SIDES = 12;
	constexpr int NUM_TRIS = 2 * NUM_SIDES;
	constexpr int NUM_VERTS = 3 * NUM_TRIS;
	constexpr float DEGREES_PER_SIDE = 360.f/ static_cast<float>(NUM_SIDES);

	Vertex ringVerts[NUM_VERTS] = {};

	for (int sideIndex = 0; sideIndex < NUM_SIDES; sideIndex++)
	{
		float startingDegrees = DEGREES_PER_SIDE * static_cast<float>(sideIndex);
		float endingDegrees = DEGREES_PER_SIDE * static_cast<float>(sideIndex + 1);
		float startingX = CosDegrees(startingDegrees);
		float startingY = SinDegrees(startingDegrees);
		float endingX = CosDegrees(endingDegrees);
		float endingY = SinDegrees(endingDegrees);
		Vec3 startingOuterPos = Vec3(center.x + (outerRadius * startingX), center.y + (outerRadius * startingY), 0);
		Vec3 endingOuterPos = Vec3(center.x + (outerRadius * endingX), center.y + (outerRadius * endingY), 0);
		Vec3 startingInnerPos = Vec3(center.x + (innerRadius * startingX), center.y + (innerRadius * startingY), 0);
		Vec3 endingInnerPos = Vec3(center.x + (innerRadius * endingX), center.y + (innerRadius * endingY), 0);

		ringVerts[(sideIndex * 6) + 0].m_pos = endingInnerPos;
		ringVerts[(sideIndex * 6) + 1].m_pos = startingInnerPos;
		ringVerts[(sideIndex * 6) + 2].m_pos = startingOuterPos;

		ringVerts[(sideIndex * 6) + 3].m_pos = endingOuterPos;
		ringVerts[(sideIndex * 6) + 4].m_pos = endingInnerPos;
		ringVerts[(sideIndex * 6) + 5].m_pos = startingOuterPos;

		

	}

	for (int vertIndex = 0; vertIndex < NUM_VERTS; vertIndex++)
	{
		ringVerts[vertIndex].m_color = lineColor;
		ringVerts[vertIndex].m_uvTexCoord = Vec2(0.f,0.f);
	}
	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray(NUM_VERTS, ringVerts);

}

void DrawFadedRing(Rgba8 innerColor, Rgba8 outerColor, float innerRadius, float outerRadius, Vec2 center)
{
	constexpr int NUM_SIDES = 12;
	constexpr int NUM_TRIS = 2 * NUM_SIDES;
	constexpr int NUM_VERTS = 3 * NUM_TRIS;
	constexpr float DEGREES_PER_SIDE = 360.f / static_cast<float>(NUM_SIDES);

	Vertex ringVerts[NUM_VERTS] = {};

	for (int sideIndex = 0; sideIndex < NUM_SIDES; sideIndex++)
	{
		float startingDegrees = DEGREES_PER_SIDE * static_cast<float>(sideIndex);
		float endingDegrees = DEGREES_PER_SIDE * static_cast<float>(sideIndex + 1);
		float startingX = CosDegrees(startingDegrees);
		float startingY = SinDegrees(startingDegrees);
		float endingX = CosDegrees(endingDegrees);
		float endingY = SinDegrees(endingDegrees);
		Vec3 startingOuterPos = Vec3(center.x + (outerRadius * startingX), center.y + (outerRadius * startingY), 0);
		Vec3 endingOuterPos = Vec3(center.x + (outerRadius * endingX), center.y + (outerRadius * endingY), 0);
		Vec3 startingInnerPos = Vec3(center.x + (innerRadius * startingX), center.y + (innerRadius * startingY), 0);
		Vec3 endingInnerPos = Vec3(center.x + (innerRadius * endingX), center.y + (innerRadius * endingY), 0);

		ringVerts[(sideIndex * 6) + 0].m_pos = endingInnerPos;
		ringVerts[(sideIndex * 6) + 1].m_pos = startingInnerPos;
		ringVerts[(sideIndex * 6) + 2].m_pos = startingOuterPos;

		ringVerts[(sideIndex * 6) + 3].m_pos = endingOuterPos;
		ringVerts[(sideIndex * 6) + 4].m_pos = endingInnerPos;
		ringVerts[(sideIndex * 6) + 5].m_pos = startingOuterPos;

		ringVerts[(sideIndex * 6) + 0].m_color = innerColor;
		ringVerts[(sideIndex * 6) + 1].m_color = innerColor;
		ringVerts[(sideIndex * 6) + 2].m_color = outerColor;

		ringVerts[(sideIndex * 6) + 3].m_color = outerColor;
		ringVerts[(sideIndex * 6) + 4].m_color = innerColor;
		ringVerts[(sideIndex * 6) + 5].m_color = outerColor;



	}

	for (int vertIndex = 0; vertIndex < NUM_VERTS; vertIndex++)
	{
		ringVerts[vertIndex].m_uvTexCoord = Vec2(0.f, 0.f);
	}

	g_engine->m_renderer->DrawVertexArray(NUM_VERTS, ringVerts);
}

void DrawGlow(Vec2 pos, float radius, Rgba8 color, unsigned char alpha)
{
	float innerRadius = 0.f;
	float outerRadius = radius;
	Rgba8 innerColor = color;
	innerColor.a = alpha;
	Rgba8 outerColor = innerColor;
	outerColor.a = 0;
	DrawFadedRing(innerColor, outerColor, innerRadius, outerRadius, pos);
}

void AddVertsForSkybox(std::vector<Vertex>& verts, Vec3 const& center, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices, int numStacks)
{
	(void)(UVs);
	float degreesPerStack = 180.f / static_cast<float>(numStacks);
	float degreesPerSlice = 360.f / static_cast<float>(numSlices);

	for (int stackIndex = 0; stackIndex < numStacks; ++stackIndex)
	{
		for (int sliceIndex = 0; sliceIndex < numSlices; ++sliceIndex)
		{
			float leftDegrees = sliceIndex * degreesPerSlice;
			float rightDegrees = (sliceIndex + 1) * degreesPerSlice;
			float bottomDegrees = stackIndex * degreesPerStack - 90.f;
			float topDegrees = (stackIndex + 1) * degreesPerStack - 90.f;
			Vec3 bottomLeft = Vec3::MakeFromPolarDegrees(bottomDegrees, leftDegrees, radius) + center;
			Vec3 bottomRight = Vec3::MakeFromPolarDegrees(bottomDegrees, rightDegrees, radius) + center;
			Vec3 topLeft = Vec3::MakeFromPolarDegrees(topDegrees, leftDegrees, radius) + center;
			Vec3 topRight = Vec3::MakeFromPolarDegrees(topDegrees, rightDegrees, radius) + center;

			float topV = 1.f - static_cast<float>((stackIndex + 1)) / static_cast<float>(numStacks);
			float bottomV = 1.f - static_cast<float>(stackIndex) / static_cast<float>(numStacks);
			float leftU = static_cast<float>(sliceIndex) / static_cast<float>(numSlices);
			float rightU = static_cast<float>((sliceIndex + 1)) / static_cast<float>(numSlices);

			if (stackIndex == numStacks - 1)
			{
				verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
				verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
				verts.push_back(Vertex(bottomRight, color, Vec2(rightU, bottomV)));
			}

			if (stackIndex == 0)
			{
				verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
				verts.push_back(Vertex(topLeft, color, Vec2(leftU, topV)));
				verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
			}

			verts.push_back(Vertex(bottomRight, color, Vec2(rightU, bottomV)));
			verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
			verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
			verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
			verts.push_back(Vertex(topLeft, color, Vec2(leftU, topV)));
			verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));

		}
	}
}

