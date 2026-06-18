#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/VertexPCUTBN.hpp"

void TransformVertexArrayXY3D(int numVerts, Vertex* vertsToTransform, float uniformScale, float rotationDegrees, Vec2 const& xyTranslation)
{
	for (int vertIndex = 0; vertIndex < numVerts; vertIndex++) {

		Vec3& pos = vertsToTransform[vertIndex].m_pos;
		TransformPositionXY3D(pos, uniformScale, rotationDegrees, xyTranslation);
	}
}

void TransformVertexArray3D(std::vector<Vertex>& verts, Mat44 const& transform)
{
	for (int vertIndex = 0; vertIndex < (int)verts.size(); ++vertIndex)
	{
		Vec3& pos = verts[vertIndex].m_pos;
		TransformPosition3D(pos, transform);
	}
}

void TransformIndexedVertexArray3D(std::vector<Vertex_PCUTBN>& verts, Mat44 const& transform)
{
	for (int vertIndex = 0; vertIndex < (int)verts.size(); ++vertIndex)
	{
		Vec3& pos = verts[vertIndex].m_position;
		TransformPosition3D(pos, transform);
		verts[vertIndex].m_normal = transform.GetIBasis3D();
		verts[vertIndex].m_normal = verts[vertIndex].m_normal.GetNormalized();
	}
}

AABB2 GetVertexBounds2D(std::vector<Vertex> const& verts)
{
	float minX = 0.f;
	float minY = 0.f;
	float maxX = 0.f;
	float maxY = 0.f;

	for (int vertIndex = 0; vertIndex < (int)verts.size(); ++vertIndex)
	{
		if (verts[vertIndex].m_pos.x < minX)
		{
			minX = verts[vertIndex].m_pos.x;
		}
		if (verts[vertIndex].m_pos.y < minY)
		{
			minY = verts[vertIndex].m_pos.y;
		}
		if (verts[vertIndex].m_pos.x > maxX)
		{
			maxX = verts[vertIndex].m_pos.x;
		}
		if (verts[vertIndex].m_pos.y > maxY)
		{
			maxY = verts[vertIndex].m_pos.y;
		}
	}

	return AABB2(minX, minY, maxX, maxY);
}

void AddVertsForCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, [[maybe_unused]] AABB2 const& UVs, int numSides)
{
	float degPerSlice = 360.f / static_cast<float>(numSides);
	float uPerSlice = (UVs.m_maxs.x - UVs.m_mins.x) / numSides;
	Mat44 endTransform = Mat44::MakeTranslation3D(end);

	Mat44 lookAtTransform = GetBillboardTransform(BillboardType::FULL_FACING, endTransform, start);

	//Make bottom disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex centerVert;
		Vertex leftVert;
		Vertex rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		centerVert.m_pos = start;
		leftVert.m_pos = start + leftPos;
		rightVert.m_pos = start + rightPos;
		centerVert.m_color = color;
		leftVert.m_color = color;
		rightVert.m_color = color;

		centerVert.m_uvTexCoord = Vec2(.5f, .5f);
		Vec2 minUV = Vec2(CosDegrees(sliceIndex * degPerSlice), SinDegrees(sliceIndex * degPerSlice));
		minUV.x = RangeMap(minUV.x, -1.f, 1.f, 0.f, 1.f);
		minUV.y = RangeMap(minUV.y, -1.f, 1.f, 0.f, 1.f);

		Vec2 maxUV = Vec2(CosDegrees((sliceIndex + 1) * degPerSlice), SinDegrees((sliceIndex + 1) * degPerSlice));
		maxUV.x = RangeMap(maxUV.x, -1.f, 1.f, 0.f, 1.f);
		maxUV.y = RangeMap(maxUV.y, -1.f, 1.f, 0.f, 1.f);
		leftVert.m_uvTexCoord = minUV;
		rightVert.m_uvTexCoord = maxUV;

		verts.push_back(rightVert);
		verts.push_back(leftVert);
		verts.push_back(centerVert);
	}

	//Make cylinder
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex bl;
		Vertex br;
		Vertex tr;
		Vertex tl;
		float leftDegrees = degPerSlice * sliceIndex;
		float rightDegrees = degPerSlice * (sliceIndex + 1);
		Vec3 leftPos = CosDegrees(leftDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightDegrees) * radius * lookAtTransform.GetKBasis3D();
		bl.m_pos = start + leftPos;
		br.m_pos = start + rightPos;
		tr.m_pos = end + rightPos;
		tl.m_pos = end + leftPos;

		float minU = (uPerSlice * sliceIndex);
		float maxU = minU + uPerSlice;
		bl.m_uvTexCoord = Vec2(minU, 0.f);
		br.m_uvTexCoord = Vec2(maxU, 0.f);
		tr.m_uvTexCoord = Vec2(maxU, 1.f);
		tl.m_uvTexCoord = Vec2(minU, 1.f);

		bl.m_color = color;
		br.m_color = color;
		tr.m_color = color;
		tl.m_color = color;

		verts.push_back(bl);
		verts.push_back(br);
		verts.push_back(tr);

		verts.push_back(bl);
		verts.push_back(tr);
		verts.push_back(tl);
	}

	//make top disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex centerVert;
		Vertex leftVert;
		Vertex rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		centerVert.m_pos = end;
		leftVert.m_pos = end + leftPos;
		rightVert.m_pos = end + rightPos;
		centerVert.m_color = color;
		leftVert.m_color = color;
		rightVert.m_color = color;

		centerVert.m_uvTexCoord = Vec2(.5f, .5f);
		Vec2 minUV = Vec2(CosDegrees(sliceIndex * degPerSlice), SinDegrees(sliceIndex * degPerSlice));
		minUV.x = RangeMap(minUV.x, -1.f, 1.f, 0.f, 1.f);
		minUV.y = RangeMap(minUV.y, -1.f, 1.f, 0.f, 1.f);

		Vec2 maxUV = Vec2(CosDegrees((sliceIndex + 1) * degPerSlice), SinDegrees((sliceIndex + 1) * degPerSlice));
		maxUV.x = RangeMap(maxUV.x, -1.f, 1.f, 0.f, 1.f);
		maxUV.y = RangeMap(maxUV.y, -1.f, 1.f, 0.f, 1.f);
		leftVert.m_uvTexCoord = minUV;
		rightVert.m_uvTexCoord = maxUV;

		verts.push_back(leftVert);
		verts.push_back(rightVert);
		verts.push_back(centerVert);
	}
}

void AddVertsForCylinder3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, AABB2 const& UVs, int numSides)
{
	float degPerSlice = 360.f / static_cast<float>(numSides);
	float uPerSlice = (UVs.m_maxs.x - UVs.m_mins.x) / numSides;
	Mat44 endTransform = Mat44::MakeTranslation3D(end);

	Mat44 lookAtTransform = GetBillboardTransform(BillboardType::FULL_FACING, endTransform, start);

	Vertex_PCUTBN centerVert;
	centerVert.m_position = start;
	centerVert.m_color = color;
	centerVert.m_uvTexCoords = Vec2(.5f, .5f);
	centerVert.m_normal = -lookAtTransform.GetIBasis3D().GetNormalized();
	Vec3 bottomBiTangent = lookAtTransform.GetJBasis3D().GetNormalized();
	Vec3 bottomTangent = lookAtTransform.GetKBasis3D().GetNormalized();
	centerVert.m_tangent = bottomTangent;
	centerVert.m_bitTangent = -bottomBiTangent;
	
	verts.push_back(centerVert);
	unsigned int startIndex = (unsigned int)verts.size() - 1;


	//Make bottom disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex_PCUTBN leftVert;
		Vertex_PCUTBN rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		leftVert.m_position = start + leftPos;
		rightVert.m_position = start + rightPos;
		centerVert.m_color = color;
		leftVert.m_color = color;
		rightVert.m_color = color;
		leftVert.m_normal = -lookAtTransform.GetIBasis3D().GetNormalized();
		rightVert.m_normal = -lookAtTransform.GetIBasis3D().GetNormalized();
		leftVert.m_tangent = bottomTangent;
		rightVert.m_tangent = bottomTangent;
		leftVert.m_bitTangent = -bottomBiTangent;
		rightVert.m_bitTangent = -bottomBiTangent;

		Vec2 minUV = Vec2(CosDegrees(sliceIndex * degPerSlice), SinDegrees(sliceIndex * degPerSlice));
		minUV.x = RangeMap(minUV.x, -1.f, 1.f, 0.f, 1.f);
		minUV.y = RangeMap(minUV.y, -1.f, 1.f, 0.f, 1.f);

		Vec2 maxUV = Vec2(CosDegrees((sliceIndex + 1) * degPerSlice), SinDegrees((sliceIndex + 1) * degPerSlice));
		maxUV.x = RangeMap(maxUV.x, -1.f, 1.f, 0.f, 1.f);
		maxUV.y = RangeMap(maxUV.y, -1.f, 1.f, 0.f, 1.f);
		leftVert.m_uvTexCoords = minUV;
		rightVert.m_uvTexCoords = maxUV;

		indexes.push_back(startIndex);
		verts.push_back(rightVert);
		indexes.push_back((unsigned int)verts.size() - 1);
		verts.push_back(leftVert);
		indexes.push_back((unsigned int)verts.size() - 1);

	}

	//Make cylinder
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex_PCUTBN bl;
		Vertex_PCUTBN br;
		Vertex_PCUTBN tr;
		Vertex_PCUTBN tl;
		float leftDegrees = degPerSlice * sliceIndex;
		float rightDegrees = degPerSlice * (sliceIndex + 1);
		float farRightDegrees = degPerSlice * (sliceIndex + 2);
		Vec3 leftPos = CosDegrees(leftDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 farRightPos = CosDegrees(farRightDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(farRightDegrees) * radius * lookAtTransform.GetKBasis3D();
		bl.m_position = start + leftPos;
		br.m_position = start + rightPos;
		
		tr.m_position = end + rightPos;
		tl.m_position = end + leftPos;

		Vec3 tlBlNormal = bl.m_position - tl.m_position;
		tlBlNormal = tlBlNormal.GetNormalized();
		Vec3 blBrNormal = br.m_position - bl.m_position;
		blBrNormal = blBrNormal.GetNormalized();
		Vec3 brFarRightNormal = (farRightPos + start) - br.m_position;
		brFarRightNormal = brFarRightNormal.GetNormalized();
		Vec3 trFarRightNormal = (farRightPos + end) - tr.m_position;
		trFarRightNormal = trFarRightNormal.GetNormalized();
		Vec3 trBrNormal = tr.m_position - br.m_position;
		trBrNormal = trBrNormal.GetNormalized();

		Vec3 blNormal = bl.m_position - start;
		blNormal = blNormal.GetNormalized();
		Vec3 brNormal = br.m_position - start;
		brNormal = brNormal.GetNormalized();

		Vec3 trNormal = tr.m_position - end;
		trNormal = trNormal.GetNormalized();
		Vec3 tlNormal = tl.m_position - end;
		tlNormal = tlNormal.GetNormalized();

		float minU = (uPerSlice * sliceIndex);
		float maxU = minU + uPerSlice;
		bl.m_uvTexCoords = Vec2(minU, 0.f);
		br.m_uvTexCoords = Vec2(maxU, 0.f);
		tr.m_uvTexCoords = Vec2(maxU, 1.f);
		tl.m_uvTexCoords = Vec2(minU, 1.f);

		bl.m_color = color;
		br.m_color = color;
		tr.m_color = color;
		tl.m_color = color;

		bl.m_normal = blNormal;
		br.m_normal = brNormal;
		tr.m_normal = trNormal;
		tl.m_normal = tlNormal;

		bl.m_tangent = blBrNormal;
		br.m_tangent = brFarRightNormal;
		tr.m_tangent = trFarRightNormal;
		tl.m_tangent = blBrNormal;

		bl.m_bitTangent = -tlBlNormal;
		br.m_bitTangent = trBrNormal;
		tr.m_bitTangent = trBrNormal;
		tl.m_bitTangent = -tlBlNormal;



		verts.push_back(bl);
		unsigned int blIndex = (unsigned int)verts.size() -1;
		verts.push_back(br);
		unsigned int brIndex = (unsigned int)verts.size() -1;
		verts.push_back(tr);
		unsigned int trIndex = (unsigned int)verts.size() -1;
		verts.push_back(tl);
		unsigned int tlIndex = (unsigned int)verts.size() - 1;

		indexes.push_back(blIndex);
		indexes.push_back(brIndex);
		indexes.push_back(trIndex);
		indexes.push_back(blIndex);
		indexes.push_back(trIndex);
		indexes.push_back(tlIndex);
	}

	Vertex_PCUTBN endCenterVert;
 	endCenterVert.m_position = end;
	endCenterVert.m_color = color;
	endCenterVert.m_uvTexCoords = Vec2(.5f, .5f);
	endCenterVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();
	Vec3 topTangent = lookAtTransform.GetJBasis3D().GetNormalized();
	Vec3 topBiTangent = lookAtTransform.GetKBasis3D().GetNormalized();
	endCenterVert.m_tangent = -topBiTangent;
	endCenterVert.m_bitTangent = topTangent;

	verts.push_back(endCenterVert);
	unsigned int endCenterIndex = (unsigned int)verts.size() - 1;

	//make top disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		
		Vertex_PCUTBN leftVert;
		Vertex_PCUTBN rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();

		leftVert.m_position = end + leftPos;
		rightVert.m_position = end + rightPos;
		leftVert.m_color = color;
		rightVert.m_color = color;
		leftVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();
		rightVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();
		leftVert.m_tangent = -topBiTangent;
		rightVert.m_tangent = -topBiTangent;
		leftVert.m_bitTangent = topTangent;
		rightVert.m_bitTangent = topTangent;

		Vec2 minUV = Vec2(CosDegrees(sliceIndex * degPerSlice), SinDegrees(sliceIndex * degPerSlice));
		minUV.x = RangeMap(minUV.x, -1.f, 1.f, 0.f, 1.f);
		minUV.y = RangeMap(minUV.y, -1.f, 1.f, 0.f, 1.f);

		Vec2 maxUV = Vec2(CosDegrees((sliceIndex + 1) * degPerSlice), SinDegrees((sliceIndex + 1) * degPerSlice));
		maxUV.x = RangeMap(maxUV.x, -1.f, 1.f, 0.f, 1.f);
		maxUV.y = RangeMap(maxUV.y, -1.f, 1.f, 0.f, 1.f);
		leftVert.m_uvTexCoords = minUV;
		rightVert.m_uvTexCoords = maxUV;

		indexes.push_back(endCenterIndex);
		verts.push_back(leftVert);
		indexes.push_back((unsigned int)verts.size() - 1);
		verts.push_back(rightVert);
		indexes.push_back((unsigned int)verts.size() - 1);

	}
}

void AddVertsForCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, [[maybe_unused]] AABB2 const& UVs, int numSides)
{
	float degPerSlice = 360.f / static_cast<float>(numSides);
	Mat44 endTransform = Mat44::MakeTranslation3D(end);

	Mat44 lookAtTransform = GetBillboardTransform(BillboardType::FULL_FACING, endTransform, start);

	//Make cylinder
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex centerVert;
		Vertex tr;
		Vertex tl;
		float leftDegrees = degPerSlice * sliceIndex;
		float rightDegrees = degPerSlice * (sliceIndex + 1);
		Vec3 leftPos = CosDegrees(leftDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightDegrees) * radius * lookAtTransform.GetKBasis3D();
		tr.m_pos = end + rightPos;
		tl.m_pos = end + leftPos;
		centerVert.m_pos = start;

		centerVert.m_color = color;
		tr.m_color = color;
		tl.m_color = color;

		verts.push_back(tr);
		verts.push_back(tl);
		verts.push_back(centerVert);
	}

	//make top disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex centerVert;
		Vertex leftVert;
		Vertex rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		centerVert.m_pos = end;
		leftVert.m_pos = end + leftPos;
		rightVert.m_pos = end + rightPos;
		centerVert.m_color = color;
		leftVert.m_color = color;
		rightVert.m_color = color;

		verts.push_back(leftVert);
		verts.push_back(rightVert);
		verts.push_back(centerVert);
	}
}

void AddVertsForCone3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, AABB2 const& UVs, int numSides)
{
	(void)(UVs);
	float degPerSlice = 360.f / static_cast<float>(numSides);
	Mat44 endTransform = Mat44::MakeTranslation3D(end);

	Mat44 lookAtTransform = GetBillboardTransform(BillboardType::FULL_FACING, endTransform, start);

	Vertex_PCUTBN startVert;
	startVert.m_position = start;
	startVert.m_color = color;
	startVert.m_normal = -lookAtTransform.GetIBasis3D().GetNormalized();
	startVert.m_bitTangent = -lookAtTransform.GetKBasis3D().GetNormalized();
	startVert.m_tangent = lookAtTransform.GetJBasis3D().GetNormalized();

	verts.push_back(startVert);
	int startIndex = (unsigned int)verts.size() - 1;

	//Make cylinder
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		
		Vertex_PCUTBN tr;
		Vertex_PCUTBN tl;
		float leftDegrees = degPerSlice * sliceIndex;
		float rightDegrees = degPerSlice * (sliceIndex + 1);
		Vec3 leftPos = CosDegrees(leftDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightDegrees) * radius * lookAtTransform.GetKBasis3D();
		tr.m_position = end + rightPos;
		tl.m_position = end + leftPos;

		tr.m_color = color;
		tl.m_color = color;

		Vec3 tlTrNormal = tr.m_position - tl.m_position;
		tlTrNormal = tlTrNormal.GetNormalized();

		Vec3 trBitangent = start - tr.m_position;
		trBitangent = trBitangent.GetNormalized();
		
		Vec3 tlBitangent = start - tl.m_position;
		tlBitangent = tlBitangent.GetNormalized();

		Vec3 trNormal = end - tr.m_position;
		Vec3 tlNormal = end - tl.m_position;

		tr.m_tangent = tlTrNormal;
		tl.m_tangent = tlTrNormal;

		tr.m_bitTangent = trBitangent;
		tl.m_bitTangent = tlBitangent;

		tr.m_normal = -trNormal;
		tl.m_normal = -tlNormal;

		verts.push_back(tr);
		indexes.push_back((unsigned int)verts.size() - 1);
		verts.push_back(tl);
		indexes.push_back((unsigned int)verts.size() - 1);
		indexes.push_back(startIndex);
	}


	Vertex_PCUTBN endVert;
	endVert.m_position = end;
	endVert.m_color = color;
	endVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();
	endVert.m_bitTangent = lookAtTransform.GetKBasis3D().GetNormalized();
	endVert.m_tangent = lookAtTransform.GetJBasis3D().GetNormalized();

	verts.push_back(endVert);
	int endIndex = (unsigned int)verts.size() - 1;

	//make top disc
	for (int sliceIndex = 0; sliceIndex < numSides; ++sliceIndex)
	{
		Vertex_PCUTBN leftVert;
		Vertex_PCUTBN rightVert;
		float leftVertDegrees = (degPerSlice * sliceIndex);
		float rightVertDegrees = (degPerSlice * (sliceIndex + 1));
		Vec3 leftPos = CosDegrees(leftVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(leftVertDegrees) * radius * lookAtTransform.GetKBasis3D();
		Vec3 rightPos = CosDegrees(rightVertDegrees) * radius * lookAtTransform.GetJBasis3D() + SinDegrees(rightVertDegrees) * radius * lookAtTransform.GetKBasis3D();

		leftVert.m_position = end + leftPos;
		rightVert.m_position = end + rightPos;

		leftVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();
		rightVert.m_normal = lookAtTransform.GetIBasis3D().GetNormalized();

		leftVert.m_tangent = -lookAtTransform.GetJBasis3D().GetNormalized();
		rightVert.m_tangent = -lookAtTransform.GetJBasis3D().GetNormalized();

		leftVert.m_bitTangent = lookAtTransform.GetKBasis3D().GetNormalized();
		rightVert.m_bitTangent = lookAtTransform.GetKBasis3D().GetNormalized();

		leftVert.m_color = color;
		rightVert.m_color = color;

		verts.push_back(leftVert);
		indexes.push_back((unsigned int)verts.size() - 1);
		verts.push_back(rightVert);
		indexes.push_back((unsigned int)verts.size() - 1);
		indexes.push_back(endIndex);
	}
}

void AddVertsForAABB2(std::vector<Vertex>& verts, Vec2 mins, Vec2 maxes, Rgba8 color, AABB2 uvCoords)
{
	verts.emplace_back(Vec3(mins.x, mins.y, 0), color, uvCoords.m_mins);
	verts.emplace_back(Vec3(maxes.x, mins.y, 0), color, Vec2(uvCoords.m_maxs.x, uvCoords.m_mins.y));
	verts.emplace_back(Vec3(maxes.x, maxes.y, 0), color, uvCoords.m_maxs);
	verts.emplace_back(Vec3(mins.x, mins.y, 0), color, uvCoords.m_mins);
	verts.emplace_back(Vec3(maxes.x, maxes.y, 0), color, uvCoords.m_maxs);
	verts.emplace_back(Vec3(mins.x, maxes.y, 0), color, Vec2(uvCoords.m_mins.x, uvCoords.m_maxs.y));
}

void AddVertsForDisc2D(std::vector<Vertex>& verts, Vec2 center, int sides, float radius, Rgba8 color)
{
	float degreesPerPickup = 360.f / static_cast<float>(sides);
	std::vector<Vec2> circleLocalVertPositions;
	for (int vertIndex = 0; vertIndex < sides; vertIndex++)
	{
		float degrees = degreesPerPickup * static_cast<float>(vertIndex);
		float discRadius = radius;
		circleLocalVertPositions.emplace_back(discRadius * CosDegrees(degrees), discRadius * SinDegrees(degrees));
	}

	for (int numTris = 0; numTris < sides; numTris++)
	{
		int startingRadiusIndex = numTris;
		int endingRadiusIndex = (numTris + 1) % sides;
		Vec2 secondVertOffset = circleLocalVertPositions[startingRadiusIndex];
		Vec2 thirdVertOffset = circleLocalVertPositions[endingRadiusIndex];
		verts.emplace_back(Vec3(center.x, center.y, 0.f), color, Vec2(0.f, 0.f));
		verts.emplace_back(Vec3(center.x + secondVertOffset.x, center.y + secondVertOffset.y, 0), color, Vec2(0.f, 0.f));
		verts.emplace_back(Vec3(center.x + thirdVertOffset.x, center.y + thirdVertOffset.y, 0), color, Vec2(0.f, 0.f));
	}
}

void AddVertsForLineSegment(std::vector<Vertex>& verts, Vec2 startingPoint, Vec2 endingPoint, float thicknessRadius, Rgba8 color)
{
	Vec2 displacementVector = endingPoint - startingPoint;
	Vec2 thicknessVector = displacementVector.GetNormalized();
	thicknessVector *= thicknessRadius;
	Vec2 LeftEndVert = endingPoint + thicknessVector.GetRotatedBy90Degrees();
	Vec2 RightEndVert = endingPoint + thicknessVector.GetRotatedByMinus90Degrees();
	Vec2 LeftStartVert = startingPoint + thicknessVector.GetRotatedBy90Degrees();
	Vec2 RightStartVert = startingPoint + thicknessVector.GetRotatedByMinus90Degrees();



	verts.emplace_back(Vec3(LeftEndVert.x, LeftEndVert.y, 0), color, Vec2(0.f,  0.f));
	verts.emplace_back(Vec3(LeftStartVert.x, LeftStartVert.y, 0), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(RightEndVert.x, RightEndVert.y, 0), color, Vec2(0.f, 0.f));

	verts.emplace_back(Vec3(LeftStartVert.x, LeftStartVert.y, 0), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(RightStartVert.x, RightStartVert.y, 0), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(RightEndVert.x, RightEndVert.y, 0), color, Vec2(0.f, 0.f));
}

void AddVertsForTriangle2D(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color)
{
	verts.emplace_back(Vec3(ccw0.x, ccw0.y, 0), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(ccw1.x, ccw1.y, 0), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(ccw2.x, ccw2.y, 0), color, Vec2(0.f, 0.f));
}

void AddVertsForOBB2(std::vector<Vertex>& verts, OBB2 boundingBox, Rgba8 color)
{
	Vec2 boxCenter = boundingBox.m_center;
	Vec2 iBasis = (boundingBox.m_halfDimensions.x * boundingBox.m_iBasisNormal);
	Vec2 jBasis = (boundingBox.m_halfDimensions.y * boundingBox.m_iBasisNormal.GetRotatedBy90Degrees());

	Vec2 localMaxs = boxCenter + iBasis + jBasis;
	Vec2 localMins = boxCenter - iBasis - jBasis;
	Vec2 localMaxYMinX = boxCenter - iBasis + jBasis;
	Vec2 localMinYMaxX = boxCenter + iBasis - jBasis;

	verts.emplace_back(Vec3(localMaxs.x, localMaxs.y, 0.f), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(localMaxYMinX.x, localMaxYMinX.y, 0.f), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(localMins.x, localMins.y, 0.f), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(localMaxs.x, localMaxs.y, 0.f), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(localMins.x, localMins.y, 0.f), color, Vec2(0.f, 0.f));
	verts.emplace_back(Vec3(localMinYMaxX.x, localMinYMaxX.y, 0.f), color, Vec2(0.f, 0.f));
}



void AddVertsForSector2D(std::vector<Vertex>& verts, Vec2 sectorTip, Vec2 sectorFwdNormal, int sides, float apertureDegrees, float sectorRadius, Rgba8 color)
{
	float sectorOrientation = Atan2Degrees(sectorFwdNormal.y, sectorFwdNormal.x);
	float degreesPerSide = apertureDegrees / static_cast<float>(sides);
	float radius = sectorRadius;

	for (int numTris = 0; numTris < sides; numTris++)
	{	
		float startDegrees = degreesPerSide * numTris + sectorOrientation - (apertureDegrees * .5f);
		float endDegrees = degreesPerSide * (numTris + 1) + sectorOrientation - (apertureDegrees * .5f);
		float startX = CosDegrees(startDegrees);
		float startY = SinDegrees(startDegrees);
		float endX = CosDegrees(endDegrees);
		float endY = SinDegrees(endDegrees);

		Vertex centerVert = Vertex(Vec3(sectorTip.x, sectorTip.y, 0.f), color, Vec2(0.f, 0.f));
		Vertex startingVert = Vertex(Vec3(sectorTip.x + radius * startX, sectorTip.y + radius * startY, 0.f), color, Vec2(0.f, 0.f));
		Vertex endingVert = Vertex(Vec3(sectorTip.x + radius * endX, sectorTip.y + radius * endY, 0.f), color, Vec2(0.f, 0.f));

		verts.push_back(centerVert);
		verts.push_back(startingVert);
		verts.push_back(endingVert);
	}
}

void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 m_start, Vec2 m_end, int sides, float m_radius, Rgba8 color)
{
	AddVertsForLineSegment(verts, m_start, m_end, m_radius, color);
	Vec2 vectorSE = m_end - m_start;
	vectorSE.Normalize();
	Vec2 vectorES = m_start - m_end;
	vectorES.Normalize();
	AddVertsForSector2D(verts, m_start, vectorES, sides,  180.f, m_radius, color);
	AddVertsForSector2D(verts, m_end, vectorSE, sides, 180.f, m_radius, color);

}

void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 arrowTail, Vec2 arrowTip, float arrowWidth, float lineThickness, Rgba8 color)
{
	Vec2 arrowIBasis = arrowTip - arrowTail;
	Vec2 arrowJBasis = arrowIBasis.GetRotatedBy90Degrees();
	Vec2 arrowLeftArm = arrowWidth * arrowIBasis.GetNormalized() + arrowJBasis.GetNormalized() * arrowWidth;
	Vec2 arrowRightArm = arrowWidth * arrowIBasis.GetNormalized() - arrowJBasis.GetNormalized() * arrowWidth;
	/*AddVertsForDisc2D(verts, arrowArm, 32, 1.f, Rgba8::Red(255));*/


	AddVertsForLineSegment(verts, arrowTail, arrowTip, lineThickness, color);
	AddVertsForLineSegment(verts, arrowTip, arrowTip - arrowLeftArm, lineThickness, color);
	AddVertsForLineSegment(verts, arrowTip, arrowTip - arrowRightArm, lineThickness, color);
}

void AddVertsForArrow3D(std::vector<Vertex>& verts, Vec3 arrowTail, Vec3 arrowTip, float radius, Rgba8 const& color, int numSides)
{
	Vec3 arrowFwdVector = arrowTip - arrowTail;
	Vec3 arrowFwdNormal = arrowFwdVector.GetNormalized();
	Vec3 arrowOffset = (arrowFwdNormal * (arrowFwdVector.GetLength() * .25f));
	AddVertsForCylinder3D(verts, arrowTail, arrowTip - arrowOffset, radius * .5f, color, AABB2::ZERO_TO_ONE, numSides);
	AddVertsForCone3D(verts, arrowTip, arrowTip - arrowOffset, radius, color, AABB2::ZERO_TO_ONE, numSides);
}

void AddVertsForQuad3D(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, AABB2 const& UVs)
{

	Vertex blVert1;
	Vertex blVert2;
	Vertex brVert;
	Vertex tlVert;
	Vertex trVert1;
	Vertex trVert2;

	blVert1.m_pos = bottomLeft;
	blVert1.m_uvTexCoord = UVs.m_mins;
	brVert.m_pos = bottomRight;
	brVert.m_uvTexCoord = Vec2(UVs.m_maxs.x, UVs.m_mins.y);
	trVert1.m_pos = topRight;
	trVert1.m_uvTexCoord = UVs.m_maxs;

	blVert2.m_pos = bottomLeft;
	blVert2.m_uvTexCoord = UVs.m_mins;
	trVert2.m_pos = topRight;
	trVert2.m_uvTexCoord = UVs.m_maxs;
	tlVert.m_pos = topLeft;
	tlVert.m_uvTexCoord = Vec2(UVs.m_mins.x, UVs.m_maxs.y);

	blVert1.m_color = color;
	blVert2.m_color = color;
	brVert.m_color = color;
	tlVert.m_color = color;
	trVert1.m_color = color;
	trVert2.m_color = color;

	verts.push_back(blVert1);
	verts.push_back(brVert);
	verts.push_back(trVert1);
	verts.push_back(blVert2);
	verts.push_back(trVert2);
	verts.push_back(tlVert);
}

void AddVertsForQuad3D(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, AABB2 const& UVs)
{
	Vertex_PCUTBN blVert;
	Vertex_PCUTBN brVert;
	Vertex_PCUTBN tlVert;
	Vertex_PCUTBN trVert;


	blVert.m_position = bottomLeft;
	blVert.m_uvTexCoords = UVs.m_mins;
	
	brVert.m_position = bottomRight;
	brVert.m_uvTexCoords = Vec2(UVs.m_maxs.x, UVs.m_mins.y);
	trVert.m_position = topRight;
	trVert.m_uvTexCoords = UVs.m_maxs;

	tlVert.m_position = topLeft;
	tlVert.m_uvTexCoords = Vec2(UVs.m_mins.x, UVs.m_maxs.y);

	Vec3 tlBlNormal = blVert.m_position - tlVert.m_position;
	tlBlNormal = tlBlNormal.GetNormalized();
	Vec3 blBrNormal = brVert.m_position - blVert.m_position;
	blBrNormal = blBrNormal.GetNormalized();

	Vec3 quadNormal = CrossProduct3D(tlBlNormal, blBrNormal);

	blVert.m_normal = quadNormal;
	brVert.m_normal = quadNormal;
	trVert.m_normal = quadNormal;
	tlVert.m_normal = quadNormal;

	blVert.m_tangent = blBrNormal;
	brVert.m_tangent = blBrNormal;
	tlVert.m_tangent = blBrNormal;
	trVert.m_tangent = blBrNormal;

	blVert.m_bitTangent = -tlBlNormal;
	brVert.m_bitTangent = -tlBlNormal;
	tlVert.m_bitTangent = -tlBlNormal;
	trVert.m_bitTangent = -tlBlNormal;

	blVert.m_color = color;
	brVert.m_color = color;
	trVert.m_color = color;
	tlVert.m_color = color;

	verts.push_back(blVert);
	int blIndex = (int) verts.size() - 1;
	verts.push_back(brVert);
	int brIndex = (int) verts.size() - 1;
	verts.push_back(trVert);
	int trIndex = (int) verts.size() - 1;
	verts.push_back(tlVert);
	int tlIndex = (int) verts.size() - 1;

	indexes.push_back(blIndex);
	indexes.push_back(brIndex);
	indexes.push_back(trIndex);
	indexes.push_back(blIndex);
	indexes.push_back(trIndex);
	indexes.push_back(tlIndex);
}

void AddVertsForAABB3(std::vector<Vertex>& verts, Vec3 const& mins, Vec3 const& maxs, Rgba8 const& color, AABB2 const& UVs)
{
	AddVertsForQuad3D(verts, mins, Vec3(maxs.x, mins.y, mins.z), Vec3(maxs.x, mins.y, maxs.z), Vec3(mins.x, mins.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, Vec3(maxs.x, mins.y, mins.z), Vec3(maxs.x, maxs.y, mins.z), maxs, Vec3(maxs.x, mins.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, Vec3(maxs.x, maxs.y, mins.z), Vec3(mins.x, maxs.y, mins.z), Vec3(mins.x, maxs.y, maxs.z), maxs, color, UVs);
	AddVertsForQuad3D(verts, Vec3(mins.x, maxs.y, mins.z), mins, Vec3(mins.x, mins.y, maxs.z), Vec3(mins.x, maxs.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, Vec3(mins.x, mins.y, maxs.z), Vec3(maxs.x, mins.y, maxs.z), maxs, Vec3(mins.x, maxs.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, Vec3(maxs.x, mins.y, mins.z), mins, Vec3(mins.x, maxs.y, mins.z), Vec3(maxs.x, maxs.y, mins.z), color, UVs);
}

void AddVertsForAABB3(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& mins, Vec3 const& maxs, Rgba8 const& color, AABB2 const& UVs)
{
	AddVertsForQuad3D(verts, indexes, mins, Vec3(maxs.x, mins.y, mins.z), Vec3(maxs.x, mins.y, maxs.z), Vec3(mins.x, mins.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, indexes, Vec3(maxs.x, mins.y, mins.z), Vec3(maxs.x, maxs.y, mins.z), maxs, Vec3(maxs.x, mins.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, indexes, Vec3(maxs.x, maxs.y, mins.z), Vec3(mins.x, maxs.y, mins.z), Vec3(mins.x, maxs.y, maxs.z), maxs, color, UVs);
	AddVertsForQuad3D(verts, indexes, Vec3(mins.x, maxs.y, mins.z), mins, Vec3(mins.x, mins.y, maxs.z), Vec3(mins.x, maxs.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, indexes, Vec3(mins.x, mins.y, maxs.z), Vec3(maxs.x, mins.y, maxs.z), maxs, Vec3(mins.x, maxs.y, maxs.z), color, UVs);
	AddVertsForQuad3D(verts, indexes, Vec3(maxs.x, mins.y, mins.z), mins, Vec3(mins.x, maxs.y, mins.z), Vec3(maxs.x, maxs.y, mins.z), color, UVs);
}

void AddVertsForSphere(std::vector<Vertex>& verts, Vec3 const& center, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices, int numStacks)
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

			float topV =  1.f - static_cast<float>((stackIndex + 1)) / static_cast<float>(numStacks);
			float bottomV = 1.f - static_cast<float>(stackIndex) / static_cast<float>(numStacks);
			float leftU = static_cast<float>(sliceIndex) / static_cast<float>(numSlices);
			float rightU = static_cast<float>((sliceIndex + 1)) / static_cast<float>(numSlices);

			if (stackIndex == numStacks - 1)
			{
				verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
				verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
				verts.push_back(Vertex(bottomRight, color, Vec2(rightU, bottomV)));
				continue;
			}

			if (stackIndex == 0)
			{
				verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
				verts.push_back(Vertex(topLeft, color, Vec2(leftU, topV)));
				verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
				continue;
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

void AddVertsForSphere(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& center, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices, int numStacks)
{
	(void)(UVs);
	float degreesPerStack = 180.f / static_cast<float>(numStacks);
	float degreesPerSlice = 360.f / static_cast<float>(numSlices);

 	Vec3 bottomPos = Vec3::MakeFromPolarDegrees(-90.f, 0.f, radius) + center;
	Vec3 topPos = Vec3::MakeFromPolarDegrees(90.f, 0.f, radius) + center;

	Vec3 polarNormal = center - bottomPos;
	polarNormal = polarNormal.GetNormalized();



	for (int stackIndex = 0; stackIndex < numStacks; ++stackIndex)
	{
		for (int sliceIndex = 0; sliceIndex < numSlices; ++sliceIndex)
		{
			float leftDegrees = sliceIndex * degreesPerSlice;
			float rightDegrees = (sliceIndex + 1) * degreesPerSlice;
			float farRightDegrees = (sliceIndex + 2) * degreesPerSlice;
			float bottomDegrees = stackIndex * degreesPerStack - 90.f;
			float topDegrees = (stackIndex + 1) * degreesPerStack - 90.f;
			float farTopDegrees = (stackIndex + 2) * degreesPerStack - 90.f;
			Vec3 bottomLeft = Vec3::MakeFromPolarDegrees(bottomDegrees, leftDegrees, radius) + center;
			Vec3 bottomRight = Vec3::MakeFromPolarDegrees(bottomDegrees, rightDegrees, radius) + center;
			Vec3 topLeft = Vec3::MakeFromPolarDegrees(topDegrees, leftDegrees, radius) + center;
			Vec3 topRight = Vec3::MakeFromPolarDegrees(topDegrees, rightDegrees, radius) + center;
			Vec3 farTopRight = Vec3::MakeFromPolarDegrees(topDegrees, farRightDegrees, radius) + center;
			Vec3 farBottomRight = Vec3::MakeFromPolarDegrees(bottomDegrees, farRightDegrees, radius) + center;
			Vec3 farRightTop = Vec3::MakeFromPolarDegrees(farTopDegrees, rightDegrees, radius) + center;
			Vec3 farLeftTop = Vec3::MakeFromPolarDegrees(farTopDegrees, leftDegrees, radius) + center;


			Vec3 farRightNormalTop = farTopRight - topRight;
			farRightNormalTop = farRightNormalTop.GetNormalized();
			Vec3 farRightNormalBottom = farBottomRight - bottomRight;
			farRightNormalBottom = farRightNormalBottom.GetNormalized();

			Vec3 farTopNormalRight = farRightTop - topRight;
			farTopNormalRight = farTopNormalRight.GetNormalized();
			Vec3 farTopNormalLeft = farLeftTop - topLeft;
			farTopNormalLeft = farTopNormalLeft.GetNormalized();

			Vec3 tlBlNormal = topLeft - bottomLeft;
			tlBlNormal = tlBlNormal.GetNormalized();
			Vec3 trBrNormal = topRight - bottomRight;
			trBrNormal = trBrNormal.GetNormalized();

			Vec3 tlTrNormal = topRight - topLeft;
			tlTrNormal = tlTrNormal.GetNormalized();
			Vec3 blBrNormal = bottomRight - bottomLeft;
			blBrNormal = blBrNormal.GetNormalized();

			Vec3 blNormal = bottomLeft - center;
			blNormal = blNormal.GetNormalized();
			Vec3 brNormal = bottomRight - center;
			brNormal = brNormal.GetNormalized();
			
			Vec3 trNormal = topRight - center;
			trNormal = trNormal.GetNormalized();
			Vec3 tlNormal = topLeft - center;
			tlNormal = tlNormal.GetNormalized();


			float topV = 1.f - static_cast<float>((stackIndex + 1)) / static_cast<float>(numStacks);
			float bottomV = 1.f - static_cast<float>(stackIndex) / static_cast<float>(numStacks);
			float leftU = static_cast<float>(sliceIndex) / static_cast<float>(numSlices);
			float rightU = static_cast<float>((sliceIndex + 1)) / static_cast<float>(numSlices);

			if (stackIndex == numStacks - 1)
			{
				
				verts.push_back(Vertex_PCUTBN(bottomLeft, color, Vec2(leftU, bottomV), blBrNormal, -tlBlNormal, blNormal));
				indexes.push_back((unsigned int)verts.size() - 1);
				verts.push_back(Vertex_PCUTBN(topRight, color, Vec2(rightU, topV), -farRightNormalTop, -farTopNormalRight, trNormal));
				indexes.push_back((unsigned int)verts.size() - 1);
				verts.push_back(Vertex_PCUTBN(bottomRight, color, Vec2(rightU, bottomV), farRightNormalBottom, -trBrNormal, brNormal));
				indexes.push_back((unsigned int)verts.size() -1);
				continue;
			}

			if (stackIndex == 0)
			{
				
				verts.push_back(Vertex_PCUTBN(bottomLeft, color, Vec2(leftU, bottomV), -farRightNormalBottom, -tlBlNormal, blNormal));
				indexes.push_back((unsigned int)verts.size() - 1);
				verts.push_back(Vertex_PCUTBN(topLeft, color, Vec2(leftU, topV), tlTrNormal, -farTopNormalLeft, trNormal));
				indexes.push_back((unsigned int)verts.size() -1);
				verts.push_back(Vertex_PCUTBN(topRight, color, Vec2(rightU, topV), farRightNormalTop, -farTopNormalRight, tlNormal));
				indexes.push_back((unsigned int)verts.size() -1);
				continue;
			}

			verts.push_back(Vertex_PCUTBN(bottomRight, color, Vec2(rightU, bottomV), farRightNormalBottom, -trBrNormal, brNormal));
			unsigned int brIndex = (unsigned int)verts.size() -1;
			verts.push_back(Vertex_PCUTBN(bottomLeft, color, Vec2(leftU, bottomV), blBrNormal, -tlBlNormal, blNormal));
			unsigned int blIndex = (unsigned int)verts.size() -1;
			verts.push_back(Vertex_PCUTBN(topRight, color, Vec2(rightU, topV), farRightNormalTop, -farTopNormalRight, trNormal));
			unsigned int trIndex = (unsigned int)verts.size() -1;
			verts.push_back(Vertex_PCUTBN(topLeft, color, Vec2(leftU, topV), blBrNormal, -farTopNormalLeft, tlNormal));
			unsigned int tlIndex = (unsigned int)verts.size() -1;

			indexes.push_back(brIndex);
			indexes.push_back(blIndex);
			indexes.push_back(trIndex);

			indexes.push_back(blIndex);
			indexes.push_back(tlIndex);
			indexes.push_back(trIndex);

		}
	}
}

void AddVertsForOBB3(std::vector<Vertex>& verts, OBB3 const& boundingBox, Rgba8 color, AABB2 const& UVs)
{

	std::vector<Vec3> vertPositions;
	boundingBox.GetCornerPoints(vertPositions);
	
	//Assuming identity transform
	Vec3 backBL = vertPositions[0];
	Vec3 backBR = vertPositions[1];
	Vec3 backTR = vertPositions[2];
	Vec3 backTL = vertPositions[3];
	Vec3 frontBL = vertPositions[4];
	Vec3 frontBR = vertPositions[5];
	Vec3 frontTR = vertPositions[6];
	Vec3 frontTL = vertPositions[7];

	AddVertsForQuad3D(verts, backBR, backBL, backTL, backTR, color, UVs);
	AddVertsForQuad3D(verts, frontBL, frontBR, frontTR, frontTL, color, UVs);
	AddVertsForQuad3D(verts, backBL, frontBL, frontTL, backTL, color, UVs);
	AddVertsForQuad3D(verts, frontBR, backBR, backTR, frontTR, color, UVs);
	AddVertsForQuad3D(verts, backTR, backTL, frontTL, frontTR, color, UVs);
	AddVertsForQuad3D(verts, backBL, backBR, frontBR, frontBL, color, UVs);

}

void AddVertsForOBB3(std::vector<Vertex_PCUTBN>& verts, std::vector<unsigned int>& indexes, OBB3 const& boundingBox, Rgba8 color, AABB2 const& UVs)
{
std::vector<Vec3> vertPositions;
	boundingBox.GetCornerPoints(vertPositions);
	
	//Assuming identity transform
	Vec3 backBL = vertPositions[0];
	Vec3 backBR = vertPositions[1];
	Vec3 backTR = vertPositions[2];
	Vec3 backTL = vertPositions[3];
	Vec3 frontBL = vertPositions[4];
	Vec3 frontBR = vertPositions[5];
	Vec3 frontTR = vertPositions[6];
	Vec3 frontTL = vertPositions[7];

	AddVertsForQuad3D(verts, indexes, backBR, backBL, backTL, backTR, color, UVs);
	AddVertsForQuad3D(verts, indexes, frontBL, frontBR, frontTR, frontTL, color, UVs);
	AddVertsForQuad3D(verts, indexes, backBL, frontBL, frontTL, backTL, color, UVs);
	AddVertsForQuad3D(verts, indexes, frontBR, backBR, backTR, frontTR, color, UVs);
	AddVertsForQuad3D(verts, indexes, backTR, backTL, frontTL, frontTR, color, UVs);
	AddVertsForQuad3D(verts, indexes, backBL, backBR, frontBR, frontBL, color, UVs);
}

