#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"


struct Vec4;
struct Vertex;
struct IntVec2;
struct AABB2;
struct AABB3;
struct OBB2;
struct Mat44;

struct RaycastResult2D
{
public:
	bool m_didImpact = false;
	float m_impactDist = -1.f;
	Vec2 m_impactPos;
	Vec2 m_impactNormal;

	Vec2 m_rayStartPoint;
	Vec2 m_rayFwdNormal;
	float m_rayMaxLength = 1.f;
};

struct RaycastResult3D
{
public:
	bool m_didImpact = false;
	float m_impactDist = -1.f;
	Vec3 m_impactPos;
	Vec3 m_impactNormal;

	Vec3 m_rayStartPoint;
	Vec3 m_rayFwdNormal;
	float m_rayMaxLength = 1.f;
};

enum class BillboardType
{
	NONE = -1,
	WORLD_UP_FACING,
	WORLD_UP_OPPOSING,
	FULL_FACING,
	FULL_OPPOSING,
	NUM
};

//Clamp and Lerp
float GetClamped(float value, float minValue, float maxValue);
float GetClampedZeroToOne(float value);
float Interpolate(float start, float end, float fractionTowardEnd);
float GetFractionWithinRange(float value, float rangeStart, float rangeEnd);
float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd);
float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd);
int RoundDownToInt(float value);

//Angle Utilities
float ConvertDegreesToRadians(float degrees);
float ConvertRadiansToDegrees(float radians);
float CosDegrees(float degrees);
float SinDegrees(float degrees);
float Atan2Degrees(float y, float x);
float GetShortestAngularDispDegrees(float startDegrees, float endDegrees);
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees);
float GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b);

float DotProduct2D(Vec2 const& a, Vec2 const& b);
float DotProduct3D(Vec3 const& a, Vec3 const& b);
float DotProduct4D(Vec4 const& a, Vec4 const& b);
float CrossProduct2D(Vec2 const& a, Vec2 const& b);
Vec3 CrossProduct3D(Vec3 const& a, Vec3 const& b);

float NormalizeByte(unsigned char byteValue);
unsigned char DenormalizeByte(float zeroToOne);

//Distance and Projection Utilities
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB);
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB);
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceSquared3D (Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB);
int	  GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB);
float GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);
Vec2 GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);

//Geometric Queries
bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB);
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB);
bool DoAABBsOverlap(AABB3 const& boxA, AABB3 const& boxB);
bool DoCylindersOverlap(Vec3 const& centerA, float radiusA, float heightA, Vec3 const& centerB, float radiusB, float heightB);
bool IsSphereInsideAABB3(Vec3 const& center, float radius, AABB3 const& box);
bool IsSphereInsideZCylinder(Vec3 const& center, float sphereRadius, Vec3 const& cylinderPos, float cylinderHeight, float cylinderRadius);
bool IsZCylinderInsideAABB3(Vec3 const& center, float radius, float height, AABB3 const& box);
bool IsPointInsideDisc2D(Vec2 const& center, float radius, Vec2 const& point);
bool IsPointInsideOBB2(OBB2 const& boundingBox, Vec2 const& referencePos);
bool IsPointInsideCapsule2D(Vec2 referencePos, Vec2 start, Vec2 end, float radius);
bool IsPointInsideTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2);
bool IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegrees, float sectorApertureDegrees, float sectorRadius);
bool IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius);
bool IsPointInsideAABB3(Vec3 const& point, Vec3 const& mins, Vec3 const& maxs);
bool IsPointInsideCylinder(Vec3 const& point, float radius, Vec3 const& start, Vec3 const& end);
bool IsPointInsideSphere(Vec3 const& point, float radius, Vec3 const& center);
Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius);
Vec2 GetNearestPointOnInfiniteLine2D(Vec2 const& referencePos, Vec2 const& positionA, Vec2 const& positionB);
Vec2 GetNearestPointOnLineSegment2D(Vec2 const& referencePos, Vec2 const& positionA, Vec2 const& positionB);
Vec2 GetNearestPointOnOBB2(OBB2 const& boundingBox, Vec2 const& referencePos);
Vec2 GetNearestPointOnCapsule2D(Vec2 referencePos, Vec2 start, Vec2 end, float radius);
Vec2 GetNearestPointOnTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2);
Vec3 GetNearestPointOnSphere(Vec3 const& referencePos, Vec3 const& sphereCenter, float sphereRadius);
Vec3 GetNearestPointOnZCylinder(Vec3 const& referencePos, Vec3 const& cylinderPos, float radius, float height);
Vec3 GetNearestPointOnAABB3(Vec3 const& referencePos, AABB3 const& cube);
bool PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint);
bool PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius);
bool PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius);
bool PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox);
bool PushCylinderOutOfFixedAABB3D(Vec3& mobileCylinderStart, float cylinderRadius, float cylinderHeight, AABB3 const& fixedBox);
bool PushDiscOutOfFixedOBB2(Vec2& mobileDiscCenter, float discRadius, OBB2 const& fixedBox);
bool PushDiscOutOfFixedCapsule2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& start, Vec2 const& end, float capsuleRadius);
RaycastResult2D RaycastVsDisc2D(Vec2 startingPosition, Vec2 endingPosition, Vec2 discCenter, float discRadius);
RaycastResult2D RaycastVsLineSegment2D(Vec2 rayStart, Vec2 rayEnd, Vec2 lineStart, Vec2 lineEnd);
RaycastResult2D RaycastVsAABB2(Vec2 const& rayStart, Vec2 const& rayEnd, AABB2 const& bounds);

RaycastResult3D RaycastVsZCylinder3D(Vec3 const& rayStart, Vec3 const& rayEnd, float radius, Vec3 const& cylinderStart, float height);
RaycastResult3D RaycastVsSphere3D(Vec3 const& rayStart, Vec3 const& rayEnd, float radius, Vec3 const& sphereCenter);
RaycastResult3D RaycastVsAABB3(Vec3 const& rayStart, Vec3 const& rayEnd, AABB3 const& cube);

//Transform Utilities
void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation);
void TransformPositionXY3D(Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 const& xyTranslation);
void TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
void TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
void TransformPosition3D(Vec3& posToTransform, Mat44 const& transform);
Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec3 const& billboardScale = Vec3(1.0f, 1.0f, 1.0f));



