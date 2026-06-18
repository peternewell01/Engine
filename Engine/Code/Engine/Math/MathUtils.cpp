#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/DebugRender.hpp"
#include "Engine/Math/AABB3.hpp"
#include <cmath>

constexpr float pi = 3.1415926535897932384626433832795f;

float GetClamped(float value, float minValue, float maxValue)
{
	if (value < minValue)
	{
		value = minValue;
	}
	if (value > maxValue)
	{
		value = maxValue;
	}

	return value;
}

float GetClampedZeroToOne(float value)
{
	if (value < 0.f)
	{
		return 0.f;
	}
	if (value > 1.f)
	{
		return 1.f;
	}
	else
	{
		return value;
	}
}

float Interpolate(float start, float end, float fractionTowardEnd)
{
	return start + (fractionTowardEnd * (end - start));
}

float GetFractionWithinRange(float value, float rangeStart, float rangeEnd)
{
	float fractionWithinRange = (value - rangeStart) / (rangeEnd - rangeStart);

	if (rangeEnd == rangeStart) {
		return 0.5f;
	}
	else
	{
		return fractionWithinRange;
	}
}

float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd)
{
	float fractionWithinRange = GetFractionWithinRange(inValue, inStart, inEnd);
	return Interpolate(outStart, outEnd, fractionWithinRange);
}

float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd)
{
	float clampedValue = GetClamped(inValue, inStart, inEnd);
	float fractionWithinRange = GetFractionWithinRange(clampedValue, inStart, inEnd);
	
	return Interpolate(outStart, outEnd, fractionWithinRange);
}

int RoundDownToInt(float value)
{
	int intValue = 0;
	if (value >= 0)
	{
		intValue = static_cast<int>(value);
	}
	if (value < 0)
	{
		if (fmodf(value, 1.f) != 0.f)
		{
			intValue = static_cast<int>(value - 1.f);
		}
		else
		{
			intValue = static_cast<int>(value);
		}
		
	}
	return intValue;
}

float ConvertDegreesToRadians(float degrees)
{
	float radians = degrees * (pi/180);
	return radians;
}

float ConvertRadiansToDegrees(float radians)
{
	float degrees = radians * (180/pi);
	return degrees;
}

float CosDegrees(float degrees)
{
	float convertedRadians = ConvertDegreesToRadians(degrees);
	float cosDegrees = cos(convertedRadians);
	return cosDegrees;

	 
}

float SinDegrees(float degrees)
{
	float convertedRadians = ConvertDegreesToRadians(degrees);
	float sinDegrees = sin(convertedRadians);
	return sinDegrees;
}

float Atan2Degrees(float y, float x)
{
	
	float atanDegrees = ConvertRadiansToDegrees(atan2(y, x));
	return atanDegrees;
}

float GetShortestAngularDispDegrees(float startDegrees, float endDegrees)
{
	
	float totalDisplacement = endDegrees - startDegrees;
	while (totalDisplacement > 180)
	{
		totalDisplacement -= 360.f;
	}
	while (totalDisplacement < -180.f)
	{
		totalDisplacement += 360.f;
	}
	return totalDisplacement;
	
}

float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees)
{
	float newOrientation = GetShortestAngularDispDegrees(currentDegrees, goalDegrees);
	
	if (abs(newOrientation) < maxDeltaDegrees)
	{
		return goalDegrees;
	}
	if (newOrientation > 0)
	{
		return currentDegrees + maxDeltaDegrees;
	}
	if (newOrientation < 0)
	{
		return currentDegrees - maxDeltaDegrees;
	}
	return newOrientation;
}

float GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b)
{
	float dotProduct = DotProduct2D(a, b);
	dotProduct /= (a.GetLength());
	dotProduct /= (b.GetLength());
	dotProduct = ConvertRadiansToDegrees(acosf(dotProduct));
	
	return dotProduct;
}

float DotProduct2D(Vec2 const& a, Vec2 const& b)
{
	return (a.x * b.x) + (a.y * b.y);
}

float DotProduct3D(Vec3 const& a, Vec3 const& b)
{
	return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

float DotProduct4D(Vec4 const& a, Vec4 const& b)
{
	return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
}

float CrossProduct2D(Vec2 const& a, Vec2 const& b)
{
	return (a.x * b.y) - (a.y * b.x);
}

Vec3 CrossProduct3D(Vec3 const& a, Vec3 const& b)
{
	return Vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

float NormalizeByte(unsigned char byteValue)
{
	float byteAsFloat = static_cast<float>(byteValue);
	return RangeMap(byteAsFloat, 0.f, 255.f, 0.f, 1.f);
}

unsigned char DenormalizeByte(float zeroToOne)
{
	float zeroTo256 = zeroToOne / (1.f / 256.f);
	zeroTo256 = GetClamped(zeroTo256, 0.f, 255.f);
	unsigned char byteValue = static_cast<unsigned char>(zeroTo256);

	return byteValue;
}

float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float distancef = sqrt(xDistance + yDistance);
	return distancef;
}


float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float distancef = xDistance + yDistance;
	return distancef;
}


float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float zDistance = positionB.z - positionA.z;
	zDistance *= zDistance;
	float distancef = sqrt(xDistance + yDistance + zDistance);
	return distancef;
}

float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float zDistance = positionB.z - positionA.z;
	zDistance *= zDistance;
	float distancef = xDistance + yDistance + zDistance;
	return distancef;
}



float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float distancef = sqrt(xDistance + yDistance);
	return distancef;
}



float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB)
{
	float xDistance = positionB.x - positionA.x;
	xDistance *= xDistance;
	float yDistance = positionB.y - positionA.y;
	yDistance *= yDistance;
	float distancef = xDistance + yDistance;
	return distancef;
}

int GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB)
{
	return abs(pointB.x - pointA.x) + abs(pointB.y - pointA.y);
}

float GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto)
{
	
	return DotProduct2D(vectorToProject, vectorToProjectOnto.GetNormalized());
}

Vec2 GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto)
{
	
	float projectedLength = GetProjectedLength2D(vectorToProject, vectorToProjectOnto);
	float orientation = vectorToProjectOnto.GetOrientationDegrees();
	Vec2 projectedVector = projectedVector.MakeFromPolarDegrees(orientation, projectedLength);
	return projectedVector;
}

bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB)
{
	float centerDistance = GetDistanceSquared2D(centerA, centerB);
	float totalRadii = radiusA + radiusB;
	totalRadii *= totalRadii;

	return centerDistance < totalRadii;
}



bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB)
{
	float centerDistance = GetDistanceSquared3D(centerA, centerB);
	float totalRadii = radiusA + radiusB;
	totalRadii *= totalRadii;

	return centerDistance < totalRadii;
}

bool DoAABBsOverlap(AABB3 const& boxA, AABB3 const& boxB)
{
	if (boxA.m_mins.x > boxB.m_maxs.x || boxA.m_maxs.x < boxB.m_mins.x)
	{
		return false;
	}

	if (boxA.m_mins.y > boxB.m_maxs.y || boxA.m_maxs.y < boxB.m_mins.y)
	{
		return false;
	}

	if (boxA.m_mins.z > boxB.m_maxs.z || boxA.m_maxs.z < boxB.m_mins.z)
	{
		return false;
	}

	return true;
}

bool DoCylindersOverlap(Vec3 const& centerA, float radiusA, float heightA, Vec3 const& centerB, float radiusB, float heightB)
{
	if (centerA.z > centerB.z && centerA.z < (centerB.z + heightB))
	{
		Vec2 flatCenterA = Vec2(centerA.x, centerA.y);
		Vec2 flatCenterB = Vec2(centerB.x, centerB.y);
		return DoDiscsOverlap(flatCenterA, radiusA, flatCenterB, radiusB);
	}
	if (centerB.z > centerA.z && centerB.z < (centerA.z + heightA))
	{
		Vec2 flatCenterA = Vec2(centerA.x, centerA.y);
		Vec2 flatCenterB = Vec2(centerB.x, centerB.y);
		return DoDiscsOverlap(flatCenterA, radiusA, flatCenterB, radiusB);
	}
	return false;
}

bool IsSphereInsideAABB3(Vec3 const& center, float radius, AABB3 const& box)
{
	Vec3 nearestPoint = GetNearestPointOnAABB3(center, box);
	
	return IsPointInsideSphere(nearestPoint, radius, center);
}

bool IsSphereInsideZCylinder(Vec3 const& center, float sphereRadius, Vec3 const& cylinderPos, float cylinderHeight, float cylinderRadius)
{
	Vec3 nearestPoint = GetNearestPointOnZCylinder(center, cylinderPos, cylinderRadius, cylinderHeight);
	

	return IsPointInsideSphere(nearestPoint, sphereRadius, center);
}

bool IsZCylinderInsideAABB3(Vec3 const& center, float radius, float height, AABB3 const& box)
{
	
	Vec3 nearestMinPoint = GetNearestPointOnAABB3(center, box);
	nearestMinPoint.z += .01f;
	Vec3 nearestMaxPoint = GetNearestPointOnAABB3(center + Vec3(0.f, 0.f, height), box);
	nearestMaxPoint.z -= .01f;

	if (IsPointInsideCylinder(nearestMinPoint, radius, center, center + Vec3(0.f, 0.f, height)) || IsPointInsideCylinder(nearestMaxPoint, radius, center, center + Vec3(0.f, 0.f, height)))
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool IsPointInsideDisc2D(Vec2 const& center, float radius, Vec2 const& point)
{
	float distanceBetweenPoints = GetDistanceSquared2D(center, point);
	if (distanceBetweenPoints < (radius * radius))
	{
		return true;
	}
	else
	{ 
		return false;
	}
}

bool IsPointInsideOBB2(OBB2 const& boundingBox, Vec2 const& referencePos)
{
	Vec2 centerToPoint = referencePos - boundingBox.m_center;
	float cpIBasis = DotProduct2D(centerToPoint, boundingBox.m_iBasisNormal);
	float cpJBasis = DotProduct2D(centerToPoint, boundingBox.m_iBasisNormal.GetRotatedBy90Degrees());

	


	if (cpIBasis > boundingBox.m_halfDimensions.x || cpIBasis < -boundingBox.m_halfDimensions.x)
	{
		return false;
	}
	if (cpJBasis > boundingBox.m_halfDimensions.y || cpJBasis < -boundingBox.m_halfDimensions.y)
	{
		return false;
	}
	return true;
	
}

bool IsPointInsideCapsule2D(Vec2 referencePos, Vec2 start, Vec2 end, float radius)
{
	Vec2 pointOnBone = GetNearestPointOnLineSegment2D(referencePos, start, end);

	return IsPointInsideDisc2D(pointOnBone, radius, referencePos);
	
}

bool IsPointInsideTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2)
{
	Vec2 pointA = ccw0;
	Vec2 pointB = ccw1;
	Vec2 pointC = ccw2;

	Vec2 vecAToB = pointB - pointA;
	Vec2 vecBToC = pointC - pointB;
	Vec2 vecCToA = pointA - pointC;

	Vec2 vecAToPoint = referencePos - pointA; 
	Vec2 vecBToPoint = referencePos - pointB;
	Vec2 vecCToPoint = referencePos - pointC;

	float sector1ABPoint = DotProduct2D(vecAToPoint, vecAToB.GetRotatedBy90Degrees());
	float sector1BAPoint = DotProduct2D(vecBToPoint, vecAToB.GetRotatedBy90Degrees());
	float sector2BCPoint = DotProduct2D(vecBToPoint, vecBToC.GetRotatedBy90Degrees());
	float sector2CBPoint = DotProduct2D(vecCToPoint, vecBToC.GetRotatedBy90Degrees());
	float sector3CAPoint = DotProduct2D(vecCToPoint, vecCToA.GetRotatedBy90Degrees());
	float sector3ACPoint = DotProduct2D(vecAToPoint, vecCToA.GetRotatedBy90Degrees());

	if (sector1ABPoint > 0.f && sector1BAPoint > 0.f && sector2BCPoint > 0.f && sector2CBPoint > 0.f && sector3CAPoint > 0.f && sector3ACPoint > 0.f)
	{
		return true;
	}
	if (sector1ABPoint < 0.f && sector1BAPoint < 0.f && sector2BCPoint < 0.f && sector2CBPoint < 0.f && sector3CAPoint < 0.f && sector3ACPoint < 0.f)
	{
		return true;
	}
	return false;
}

bool IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegrees, float sectorApertureDegrees, float sectorRadius)
{
	if (IsPointInsideDisc2D(sectorTip, sectorRadius, point))
	{
		Vec2 tipToPoint = point - sectorTip;
		float pointOrientation = tipToPoint.GetOrientationDegrees();
		float angularDisplacement = GetShortestAngularDispDegrees(sectorFwdDegrees, pointOrientation);

		if (fabsf(angularDisplacement) <= sectorApertureDegrees / 2)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
	
}

bool IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius)
{
	if (IsPointInsideDisc2D(sectorTip, sectorRadius, point))
	{
		Vec2 tipToPoint = point - sectorTip;
		float dotToCompare = DotProduct2D(sectorFwdNormal, tipToPoint.GetNormalized());
		float sectorOrientation = sectorFwdNormal.GetOrientationDegrees();
		Vec2 limitVector = Vec2::MakeFromPolarDegrees(sectorOrientation + sectorApertureDegrees * .5f, sectorRadius);
		float minimumAgreement = DotProduct2D(limitVector.GetNormalized(), sectorFwdNormal);

		if (dotToCompare >= minimumAgreement)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}

}

bool IsPointInsideAABB3(Vec3 const& point, Vec3 const& mins, Vec3 const& maxs)
{
	if (point.x <= mins.x || point.y <= mins.y || point.z <= mins.z)
	{
		return false;
	}

	if (point.x >= maxs.x || point.y >= maxs.y || point.z >= maxs.z)
	{
		return false;
	}

	return true;
}

bool IsPointInsideCylinder(Vec3 const& point, float radius, Vec3 const& start, Vec3 const& end)
{
	if (point.z <= start.z)
	{
		return false;
	}

	if (point.z >= end.z)
	{
		return false;
	}

	Vec3 midpoint = (start + end) * .5f;


	return IsPointInsideDisc2D(Vec2(start.x, start.y), radius, Vec2(point.x, point.y));
}

bool IsPointInsideSphere(Vec3 const& point, float radius, Vec3 const& center)
{
	float distanceSquared = GetDistanceSquared3D(point, center);
	if (distanceSquared >= (radius * radius))
	{
		return false;
	}
	else
	{
		return true;
	}

}

Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius)
{
	if (IsPointInsideDisc2D(discCenter, discRadius, referencePos))
	{
		return referencePos;
	}
	else
	{
		Vec2 pointDirection = referencePos - discCenter;
		
		return discCenter + pointDirection.GetClamped(discRadius);
	}
	
}

Vec2 GetNearestPointOnInfiniteLine2D(Vec2 const& referencePos, Vec2 const& positionA, Vec2 const& positionB)
{
	Vec2 startToPoint = referencePos - positionA;
	Vec2 startToEnd = positionB - positionA;
	Vec2 startToNearest = GetProjectedVector2D(startToPoint, startToEnd);

	return startToNearest + positionA;
}

Vec2 GetNearestPointOnLineSegment2D(Vec2 const& referencePos, Vec2 const& positionA, Vec2 const& positionB)
{
	Vec2 startToPoint = referencePos - positionA;
	Vec2 startToEnd = positionB - positionA;
	Vec2 endToStart = positionA - positionB;
	Vec2 endToPoint = referencePos - positionB;

	if (DotProduct2D(startToPoint, startToEnd) <= 0)
	{
		return positionA;
	}
	if (DotProduct2D(endToPoint, endToStart) <= 0)
	{
		return positionB;
	}
	else
	{
		Vec2 startToNearest = GetProjectedVector2D(startToPoint, startToEnd);

		return startToNearest + positionA;
	}
}

Vec2 GetNearestPointOnOBB2(OBB2 const& boundingBox, Vec2 const& referencePos)
{
	if (IsPointInsideOBB2(boundingBox, referencePos))
	{
		return referencePos;
	}
	else
	{
		Vec2 centerToPoint = referencePos - boundingBox.m_center;
		float cpIBasis = DotProduct2D(centerToPoint, boundingBox.m_iBasisNormal);
		float cpJBasis = DotProduct2D(centerToPoint, boundingBox.m_iBasisNormal.GetRotatedBy90Degrees());
		float cpIBasisNearest = GetClamped(cpIBasis, -boundingBox.m_halfDimensions.x, boundingBox.m_halfDimensions.x);
		float cpJBasisNearest = GetClamped(cpJBasis, -boundingBox.m_halfDimensions.y, boundingBox.m_halfDimensions.y);

		Vec2 nearestPoint = boundingBox.m_center + (cpIBasisNearest * boundingBox.m_iBasisNormal) + (cpJBasisNearest * boundingBox.m_iBasisNormal.GetRotatedBy90Degrees());
		return nearestPoint;
	}
	
}

Vec2 GetNearestPointOnCapsule2D(Vec2 referencePos, Vec2 start, Vec2 end, float radius)
{
	Vec2 pointOnBone = GetNearestPointOnLineSegment2D(referencePos, start, end);

		return GetNearestPointOnDisc2D(referencePos, pointOnBone, radius);
}

Vec2 GetNearestPointOnTriangle2D(Vec2 referencePos, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2)
{
	Vec2 pointA = ccw0;
	Vec2 pointB = ccw1;
	Vec2 pointC = ccw2;

	if (IsPointInsideTriangle2D(referencePos, ccw0, ccw1, ccw2))
	{
		return referencePos;
	}
	else
	{
		Vec2 vectorAB = pointB - pointA;
		Vec2 vectorAC = pointC - pointA;
		Vec2 vectorBA = pointA - pointB;
		Vec2 vectorBC = pointC - pointB;
		Vec2 vectorCA = pointA - pointC;
		Vec2 vectorCB = pointB - pointC;

		Vec2 vectorAP = referencePos - pointA;
		Vec2 vectorBP = referencePos - pointB;
		Vec2 vectorCP = referencePos - pointC;

		float dotAPToAB = DotProduct2D(vectorAP, vectorAB);
		float dotAPToAC = DotProduct2D(vectorAP, vectorAC);
		float dotBPToBA = DotProduct2D(vectorBP, vectorBA);
		float dotBPToBC = DotProduct2D(vectorBP, vectorBC);
		float dotCPToCA = DotProduct2D(vectorCP, vectorCA);
		float dotCPToCB = DotProduct2D(vectorCP, vectorCB);

		if (dotAPToAB < 0 && dotAPToAC < 0)
		{
			return pointA;
		}
		else if (dotBPToBA < 0 && dotBPToBC < 0)
		{
			return pointB;
		}
		else if (dotCPToCA < 0 && dotCPToCB < 0)
		{
			return pointC;
		}
		else
		{
			if (dotAPToAB > 0 && dotBPToBA > 0)
			{
				if (DotProduct2D(vectorAP, vectorBA.GetRotatedByMinus90Degrees()) < 0)
				{
					return pointA + GetProjectedVector2D(vectorAP, vectorAB.GetNormalized());
				}
			}
			if (dotCPToCB > 0 && dotBPToBC > 0)
			{
				if (DotProduct2D(vectorBP, vectorCB.GetRotatedByMinus90Degrees()) < 0)
				{
					return  pointB + GetProjectedVector2D(vectorBP, vectorBC.GetNormalized());
				}
			}
			if (dotCPToCA > 0 && dotAPToAC > 0)
			{
				if (DotProduct2D(vectorCP, vectorAC.GetRotatedByMinus90Degrees()) < 0)
				{
					return pointC + GetProjectedVector2D(vectorCP, vectorCA.GetNormalized());
				}
			}
			return Vec2(0.f, 0.f);
		}
	}
}

Vec3 GetNearestPointOnSphere(Vec3 const& referencePos, Vec3 const& sphereCenter, float sphereRadius)
{
	Vec3 centerToRef = referencePos - sphereCenter;
	centerToRef = centerToRef.GetClampedToMaxLength(sphereRadius);
	return sphereCenter + centerToRef;
}

Vec3 GetNearestPointOnZCylinder(Vec3 const& referencePos, Vec3 const& cylinderPos, float radius, float height)
{
	Vec2 flatNearestPoint = GetNearestPointOnDisc2D(Vec2(referencePos.x, referencePos.y), Vec2(cylinderPos.x, cylinderPos.y), radius);
	float nearestZ = GetClamped(referencePos.z, cylinderPos.z, cylinderPos.z + height);
	Vec3 nearestPoint = Vec3(flatNearestPoint.x, flatNearestPoint.y, nearestZ);
	return nearestPoint;
}

Vec3 GetNearestPointOnAABB3(Vec3 const& referencePos, AABB3 const& cube)
{
	Vec3 nearestPoint = referencePos;
	nearestPoint.x = GetClamped(nearestPoint.x, cube.m_mins.x, cube.m_maxs.x);
	nearestPoint.y = GetClamped(nearestPoint.y, cube.m_mins.y, cube.m_maxs.y);
	nearestPoint.z = GetClamped(nearestPoint.z, cube.m_mins.z, cube.m_maxs.z);
	return nearestPoint;
}

bool PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint)
{
	if (IsPointInsideDisc2D(mobileDiscCenter, discRadius, fixedPoint))
	{
		Vec2 displacementVector = mobileDiscCenter - fixedPoint;
		float length = displacementVector.GetLength();
		displacementVector.Normalize();
		displacementVector *= discRadius - length;
		mobileDiscCenter += displacementVector;
		return true;
	}
	else
	{
		return false;
	}
}

bool PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius)
{
	if (DoDiscsOverlap(mobileDiscCenter, discRadius, fixedDiscCenter, fixedDiscRadius))
	{
		Vec2 displacementVector = mobileDiscCenter - fixedDiscCenter;
		float distanceBetweenCenters = GetDistance2D(mobileDiscCenter, fixedDiscCenter);
		float overlapDepth = (fixedDiscRadius + discRadius) - distanceBetweenCenters;
		displacementVector.Normalize();
		displacementVector *= overlapDepth;
		mobileDiscCenter += displacementVector;
		
		
		
		return true;
	}
	else
	{
		return false;
	}
}

bool PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius)
{
	
	if (DoDiscsOverlap(aCenter, aRadius, bCenter, bRadius))
	{
		Vec2 aDisplacementVector = aCenter - bCenter;
		float distanceBetweenCenters = GetDistance2D(aCenter, bCenter);
		float overlapDepth = (bRadius + aRadius) - distanceBetweenCenters;
		overlapDepth /= 2;
		aDisplacementVector.Normalize();
		aDisplacementVector *= overlapDepth;
		aCenter += aDisplacementVector;
		Vec2 bDisplacementVector = bCenter - aCenter;
		bDisplacementVector.Normalize();
		bDisplacementVector *= overlapDepth;
		bCenter += bDisplacementVector;


		return true;
	}
	else
	{
		return false;
	}
}

bool PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox)
{
	Vec2 nearestBoxPoint = fixedBox.GetNearestPoint(mobileDiscCenter);
	if (nearestBoxPoint != mobileDiscCenter)
	{
		if (GetDistance2D(mobileDiscCenter, nearestBoxPoint) < discRadius)
		{
			Vec2 displacementVector = mobileDiscCenter - nearestBoxPoint;
			float length = displacementVector.GetLength();
			displacementVector.Normalize();
			float overlapDistance = discRadius - length;
			displacementVector *= overlapDistance;
			mobileDiscCenter += displacementVector;
			return true;
		}
	}
	
		return false;
	
	
}

bool PushCylinderOutOfFixedAABB3D(Vec3& mobileCylinderStart, [[maybe_unused]] float cylinderRadius, float cylinderHeight, AABB3 const& fixedBox)
{
	if (mobileCylinderStart.z + cylinderHeight > fixedBox.m_mins.z && mobileCylinderStart.z < fixedBox.m_mins.z)
	{
		float overlapAmount = (mobileCylinderStart.z + cylinderHeight) - fixedBox.m_mins.z;
		mobileCylinderStart.z -= overlapAmount;
		return true;
	}
	if (mobileCylinderStart.z < fixedBox.m_maxs.z && mobileCylinderStart.z + cylinderHeight > fixedBox.m_maxs.z)
	{
		float overlapAmount = (mobileCylinderStart.z + cylinderHeight) - fixedBox.m_mins.z;
		mobileCylinderStart.z += overlapAmount;
		return true;
	}
	return false;
	
}

bool PushDiscOutOfFixedOBB2(Vec2& mobileDiscCenter, float discRadius, OBB2 const& fixedBox)
{
	Vec2 nearestPoint = GetNearestPointOnOBB2(fixedBox, mobileDiscCenter);

	if (mobileDiscCenter != nearestPoint)
	{
		if (GetDistance2D(nearestPoint, mobileDiscCenter) < discRadius)
		{
			Vec2 boxToDisc = mobileDiscCenter - fixedBox.m_center;

			float boxLocalDiscI = DotProduct2D(boxToDisc, fixedBox.m_iBasisNormal);
			float boxLocalDiscJ = DotProduct2D(boxToDisc, fixedBox.m_iBasisNormal.GetRotatedBy90Degrees());
			Vec2 boxLocalDiscCoords = Vec2(boxLocalDiscI, boxLocalDiscJ);
			float bdIBasisNearest = GetClamped(boxLocalDiscI, -fixedBox.m_halfDimensions.x, fixedBox.m_halfDimensions.x);
			float bdJBasisNearest = GetClamped(boxLocalDiscJ, -fixedBox.m_halfDimensions.y, fixedBox.m_halfDimensions.y);
			Vec2 boxLocalNearestCoords = Vec2(bdIBasisNearest, bdJBasisNearest);

			Vec2 nearestToDisc = boxLocalDiscCoords - boxLocalNearestCoords;
			float overlapLength = discRadius - nearestToDisc.GetLength();
			boxLocalDiscCoords += nearestToDisc.GetNormalized() * overlapLength;

			mobileDiscCenter = fixedBox.m_center + (boxLocalDiscCoords.x * fixedBox.m_iBasisNormal) + (boxLocalDiscCoords.y * fixedBox.m_iBasisNormal.GetRotatedBy90Degrees());


			return true;
		}
	}
	
	return false;

}

bool PushDiscOutOfFixedCapsule2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& start, Vec2 const& end, float capsuleRadius)
{
	Vec2 nearestPoint = GetNearestPointOnCapsule2D(mobileDiscCenter, start, end, capsuleRadius);

	if (IsPointInsideDisc2D(mobileDiscCenter, discRadius, nearestPoint))
	{
		Vec2 pointOnBone = GetNearestPointOnLineSegment2D(nearestPoint, start, end);

		return PushDiscOutOfFixedDisc2D(mobileDiscCenter, discRadius, pointOnBone, capsuleRadius);
	}
	return false;
}

RaycastResult2D RaycastVsDisc2D(Vec2 startingPosition, Vec2 endingPosition, Vec2 discCenter, float discRadius)
{
	RaycastResult2D result;
	result.m_rayStartPoint = startingPosition;
	result.m_impactPos = startingPosition;
	result.m_impactNormal = Vec2(0.f, 0.f);
	result.m_rayFwdNormal = (endingPosition - startingPosition).GetNormalized();
	result.m_rayMaxLength = (endingPosition - startingPosition).GetLength();

	if (IsPointInsideDisc2D(discCenter, discRadius, startingPosition))
	{
		result.m_rayFwdNormal = (endingPosition - startingPosition).GetNormalized();
		result.m_rayMaxLength = (endingPosition - startingPosition).GetLength();
		result.m_impactNormal = -result.m_rayFwdNormal;
		result.m_impactDist = 0.f;
		result.m_impactPos = startingPosition;
		result.m_didImpact = true;
		result.m_rayStartPoint = startingPosition;
		return result;
	}

	Vec2 rayIBasis = endingPosition - startingPosition;
	Vec2 rayJBasis = rayIBasis.GetRotatedBy90Degrees();
	Vec2 vectorSC =	discCenter - startingPosition;
	float leftRightDotProduct = DotProduct2D(rayJBasis.GetNormalized(), vectorSC);
	
	if (leftRightDotProduct > discRadius || leftRightDotProduct < -discRadius)
	{
		return result;
	}
	float frontDotProduct = DotProduct2D(rayIBasis.GetNormalized(), vectorSC);
	if (frontDotProduct < 0 || frontDotProduct > rayIBasis.GetLength() + discRadius)
	{
		return result;
	}
	float impactPointMagnitudeSquared = (discRadius * discRadius) - (leftRightDotProduct * leftRightDotProduct);
	result.m_impactDist = frontDotProduct - sqrtf(impactPointMagnitudeSquared);
	if (result.m_impactDist > rayIBasis.GetLength() || result.m_impactDist < 0.f)
	{
		return result;
	}
	result.m_rayFwdNormal = (endingPosition - startingPosition).GetNormalized();
	result.m_rayMaxLength = (endingPosition - startingPosition).GetLength();
	result.m_didImpact = true;
	result.m_rayStartPoint = startingPosition;
	result.m_impactPos = startingPosition + rayIBasis.GetNormalized() * result.m_impactDist;
	result.m_didImpact = true;

	result.m_impactNormal = (result.m_impactPos - discCenter).GetNormalized();
	

	return result;
}
RaycastResult2D RaycastVsLineSegment2D(Vec2 rayStart, Vec2 rayEnd, Vec2 lineStart, Vec2 lineEnd)
{
	RaycastResult2D result;
	result.m_rayStartPoint = rayStart;
	result.m_impactPos = rayStart;
	result.m_impactNormal = Vec2(0.f, 0.f);
	result.m_rayFwdNormal = (rayEnd - rayStart).GetNormalized();
	result.m_rayMaxLength = (rayEnd - rayStart).GetLength();

	Vec2 rayJBasis = result.m_rayFwdNormal.GetRotatedBy90Degrees();
	Vec2 rsToLS = lineStart - rayStart;
	Vec2 rsToLE = lineEnd - rayStart;

	float lineStartJAgreement = DotProduct2D(rsToLS, rayJBasis);
	float lineEndJAgreement = DotProduct2D(rsToLE, rayJBasis);

	if (lineStartJAgreement * lineEndJAgreement > 0)
	{
		return result;
	}

	float lineStartIAgreement = DotProduct2D(rsToLS, result.m_rayFwdNormal);
	float lineEndIAgreement = DotProduct2D(rsToLE, result.m_rayFwdNormal);

	if (lineStartIAgreement < 0 && lineEndIAgreement < 0)
	{
		return result;
	}
	if (lineStartIAgreement > result.m_rayMaxLength && lineEndIAgreement > result.m_rayMaxLength)
	{
		return result;
	}

	float hitFraction = lineStartJAgreement / (lineStartJAgreement - lineEndJAgreement);
	float impactDist;

	impactDist = lineStartIAgreement + (hitFraction * (lineEndIAgreement - lineStartIAgreement));


	if (impactDist <= 0 || impactDist >= result.m_rayMaxLength)
	{
		return result;
	}
	
	Vec2 impactNormal = (lineEnd - lineStart).GetNormalized();
	impactNormal = impactNormal.GetRotatedBy90Degrees();

	if (DotProduct2D(impactNormal, result.m_rayFwdNormal) > 0)
	{
		impactNormal *= -1;
	}

	result.m_didImpact = true;
	result.m_impactDist = impactDist;
	result.m_impactNormal = impactNormal;
	result.m_impactPos = rayStart + result.m_rayFwdNormal * impactDist;
	
	return result;
}

RaycastResult2D RaycastVsAABB2(Vec2 const& rayStart, Vec2 const& rayEnd, AABB2 const& bounds)
{
	RaycastResult2D result; 
	result.m_rayStartPoint = rayStart;
	result.m_rayFwdNormal = (rayEnd - rayStart).GetNormalized();
	result.m_rayMaxLength = GetDistance2D(rayStart, rayEnd);
	if (rayStart.x < bounds.m_mins.x && rayEnd.x < bounds.m_mins.x)
	{
		return result;
	}
	if (rayStart.y < bounds.m_mins.y && rayEnd.y < bounds.m_mins.y)
	{
		return result;
	}
	if (rayStart.x > bounds.m_maxs.x && rayEnd.x > bounds.m_maxs.x)
	{
		return result;
	}
	if (rayStart.y > bounds.m_maxs.y && rayEnd.y > bounds.m_maxs.y)
	{
		return result;
	}
	if (bounds.IsPointInside(rayStart))
	{
		result.m_didImpact = true;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -result.m_rayFwdNormal;
		result.m_impactDist = 0.f;
		return result;
	}

	float rayXBounds = result.m_rayFwdNormal.x * result.m_rayMaxLength;
	float rayYBounds = result.m_rayFwdNormal.y * result.m_rayMaxLength;

	float xBeginOverlapT = (bounds.m_mins.x - rayStart.x) / rayXBounds;
	float xEndOverlapT = (bounds.m_maxs.x - rayStart.x) / rayXBounds;

	float yBeginOverlapT = (bounds.m_mins.y - rayStart.y) / rayYBounds;
	float yEndOverlapT = (bounds.m_maxs.y - rayStart.y) / rayYBounds;

	if (xBeginOverlapT > xEndOverlapT)
	{
		float tempOverlap = xBeginOverlapT;
		xBeginOverlapT = xEndOverlapT;
		xEndOverlapT = tempOverlap;
	}
	if (yBeginOverlapT > yEndOverlapT)
	{
		float tempOverlap = yBeginOverlapT;
		yBeginOverlapT = yEndOverlapT;
		yEndOverlapT = tempOverlap;
	}

	if (xBeginOverlapT < yBeginOverlapT && yBeginOverlapT < xEndOverlapT)
	{
		result.m_didImpact = true;
		result.m_impactDist = result.m_rayMaxLength * yBeginOverlapT;
		result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
		result.m_impactNormal = Vec2(0.f, 1.f);
	}
	
	if (yBeginOverlapT < xBeginOverlapT && xBeginOverlapT < yEndOverlapT)
	{
		result.m_didImpact = true;
		result.m_impactDist = result.m_rayMaxLength * xBeginOverlapT;
		result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
		result.m_impactNormal = Vec2(1.f, 0.f);
		
	}

	if (DotProduct2D(result.m_rayFwdNormal, result.m_impactNormal) > 0)
	{
		result.m_impactNormal *= -1.f;
	}

	return result;
}

RaycastResult3D RaycastVsZCylinder3D(Vec3 const& rayStart, Vec3 const& rayEnd, float radius, Vec3 const& cylinderStart, float height)
{
	RaycastResult3D result;
	result.m_rayStartPoint = rayStart;
	result.m_rayFwdNormal = (rayEnd - rayStart).GetNormalized();
	result.m_rayMaxLength = (rayEnd - rayStart).GetLength();
// 	
	Vec3 cylinderEnd = Vec3(cylinderStart.x, cylinderStart.y, cylinderStart.z + height);

	if (IsPointInsideCylinder(rayStart, radius, cylinderStart, cylinderEnd))
	{
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -result.m_rayFwdNormal;
		return result;
	}

	if (rayStart.z < cylinderStart.z && rayEnd.z < cylinderStart.z || rayStart.z > (cylinderStart.z + height) && rayEnd.z >(cylinderStart.z + height))
	{
		return result;
	}
	float minX = cylinderStart.x - radius;
	float maxX = cylinderStart.x + radius;
	if (rayStart.x < minX && rayEnd.x < minX || rayStart.x > maxX && rayEnd.x > maxX)
	{
		return result;
	}
	float minY = cylinderStart.y - radius;
	float maxY = cylinderStart.y + radius;
	if (rayStart.y < minY && rayEnd.y < minY || rayStart.y > maxY && rayEnd.y > maxY)
	{
		return result;
	}

	Vec2 rayIBasis = Vec2(result.m_rayFwdNormal.x, result.m_rayFwdNormal.y).GetNormalized();
	Vec2 rayJBasis = rayIBasis.GetRotatedBy90Degrees().GetNormalized();
	Vec2 vectorSC = Vec2(cylinderStart.x, cylinderStart.y) - Vec2(rayStart.x, rayStart.y);
	Vec2 xyRay = Vec2(rayEnd.x - rayStart.x, rayEnd.y - rayStart.y);
	float flatLength = xyRay.GetLength();
	float leftRightDot = DotProduct2D(rayJBasis, vectorSC);

	if (leftRightDot > radius || leftRightDot < -radius)
	{
		return result;
	}
	float frontDot = DotProduct2D(rayIBasis, vectorSC);
	float impactPointMagnitude = sqrtf((radius * radius) - (leftRightDot * leftRightDot));
	float xyOverlapT = (frontDot - impactPointMagnitude) / flatLength;
	xyOverlapT = GetClampedZeroToOne(xyOverlapT);
	float xyEndOverlapT = (frontDot + impactPointMagnitude) / flatLength;
	xyEndOverlapT = GetClampedZeroToOne(xyEndOverlapT);

	float rayZBounds = rayEnd.z - rayStart.z;
	float zBeginOverlapT = (cylinderStart.z - rayStart.z) / rayZBounds;
	zBeginOverlapT = GetClampedZeroToOne(zBeginOverlapT);

	float zEndOverlapT = ((cylinderStart.z + height) - rayStart.z) / rayZBounds;
	zEndOverlapT = GetClampedZeroToOne(zEndOverlapT);

	if (zBeginOverlapT > zEndOverlapT)
	{
		float tempOverlap = zBeginOverlapT;
		zBeginOverlapT = zEndOverlapT;
		zEndOverlapT = tempOverlap;
	}

	if (zBeginOverlapT < xyOverlapT && xyOverlapT < zEndOverlapT)
	{
		result.m_didImpact = true;
		result.m_impactDist = result.m_rayMaxLength * xyOverlapT;
		result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
		result.m_impactNormal = (result.m_impactPos - cylinderStart);
		result.m_impactNormal.z = 0.f;
		result.m_impactNormal = result.m_impactNormal.GetNormalized();
		return result;
	}
	if (xyOverlapT < zBeginOverlapT && zBeginOverlapT < xyEndOverlapT)
	{
		result.m_didImpact = true;
		result.m_impactDist = result.m_rayMaxLength * zBeginOverlapT;
		result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
		result.m_impactNormal = Vec3(0.f, 0.f, 1.f);
		if (DotProduct3D(result.m_impactNormal, result.m_rayFwdNormal) > 0.f)
		{
			result.m_impactNormal.z *= -1.f;
		}
		return result;
	}
	if(frontDot < 0.f || frontDot > flatLength + radius)
	{
		return result;
	}

	return result;
}

RaycastResult3D RaycastVsSphere3D(Vec3 const& rayStart, Vec3 const& rayEnd, float radius, Vec3 const& sphereCenter)
{
	RaycastResult3D result;
	result.m_rayStartPoint = rayStart;
	result.m_rayFwdNormal = (rayEnd - rayStart).GetNormalized();
	result.m_rayMaxLength = (rayEnd - rayStart).GetLength();

	if (IsPointInsideSphere(rayStart, radius, sphereCenter))
	{
		return result;
	}

	Vec3 startToCenterVec = (sphereCenter - rayStart);
	Vec3 tempJBasis = startToCenterVec;
	float iBasisInfluence = DotProduct3D(tempJBasis, result.m_rayFwdNormal);
	Vec3 jBasisIVector = iBasisInfluence * result.m_rayFwdNormal;
	tempJBasis -= jBasisIVector;
	tempJBasis = tempJBasis.GetNormalized();


	float leftRightDot = DotProduct3D(startToCenterVec, tempJBasis);

	if (leftRightDot > radius || leftRightDot < -radius)
	{
		return result;
	}

	float frontDot = DotProduct3D(startToCenterVec, result.m_rayFwdNormal);

	if (frontDot < 0.f || frontDot > result.m_rayMaxLength + radius)
	{
		return result;
	}

	float impactPointDist = sqrtf((radius * radius) - (leftRightDot * leftRightDot));
	result.m_didImpact = true;
	result.m_impactDist = frontDot - impactPointDist;
	result.m_impactPos = rayStart + (result.m_rayFwdNormal * result.m_impactDist);
	result.m_impactNormal = (result.m_impactPos - sphereCenter).GetNormalized();

	return result;
}

RaycastResult3D RaycastVsAABB3(Vec3 const& rayStart, Vec3 const& rayEnd, AABB3 const& cube)
{
	RaycastResult3D result;
	result.m_rayStartPoint = rayStart;
	result.m_rayFwdNormal = (rayEnd - rayStart).GetNormalized();
	result.m_rayMaxLength = GetDistance3D(rayStart, rayEnd);
	if (rayStart.x < cube.m_mins.x && rayEnd.x < cube.m_mins.x)
	{
		return result;
	}
	if (rayStart.y < cube.m_mins.y && rayEnd.y < cube.m_mins.y)
	{
		return result;
	}
	if (rayStart.x > cube.m_maxs.x && rayEnd.x > cube.m_maxs.x)
	{
		return result;
	}
	if (rayStart.y > cube.m_maxs.y && rayEnd.y > cube.m_maxs.y)
	{
		return result;
	}
	if (rayStart.z < cube.m_mins.z && rayEnd.z < cube.m_mins.z)
	{
		return result;
	}
	if (rayStart.z > cube.m_maxs.z && rayEnd.z > cube.m_maxs.z)
	{
		return result;
	}
	if (IsPointInsideAABB3(rayStart, cube.m_mins, cube.m_maxs))
	{
		result.m_didImpact = true;
		result.m_impactPos = rayStart;
		result.m_impactNormal = -result.m_rayFwdNormal;
		result.m_impactDist = 0.f;
		return result;
	}

	float rayXBounds = result.m_rayFwdNormal.x * result.m_rayMaxLength;
	float rayYBounds = result.m_rayFwdNormal.y * result.m_rayMaxLength;
	float rayZBounds = result.m_rayFwdNormal.z * result.m_rayMaxLength;

	float xBeginOverlapT = (cube.m_mins.x - rayStart.x) / rayXBounds;
	xBeginOverlapT = GetClampedZeroToOne(xBeginOverlapT);
	float xEndOverlapT = (cube.m_maxs.x - rayStart.x) / rayXBounds;
	xEndOverlapT = GetClampedZeroToOne(xEndOverlapT);

	float yBeginOverlapT = (cube.m_mins.y - rayStart.y) / rayYBounds;
	yBeginOverlapT = GetClampedZeroToOne(yBeginOverlapT);
	float yEndOverlapT = (cube.m_maxs.y - rayStart.y) / rayYBounds;
	yEndOverlapT = GetClampedZeroToOne(yEndOverlapT);

	float zBeginOverlapT = (cube.m_mins.z - rayStart.z) / rayZBounds;
	zBeginOverlapT = GetClampedZeroToOne(zBeginOverlapT);
	float zEndOverlapT = (cube.m_maxs.z - rayStart.z) / rayZBounds;
	zEndOverlapT = GetClampedZeroToOne(zEndOverlapT);

	if (xBeginOverlapT > xEndOverlapT)
	{
		float tempOverlap = xBeginOverlapT;
		xBeginOverlapT = xEndOverlapT;
		xEndOverlapT = tempOverlap;
	}
	if (yBeginOverlapT > yEndOverlapT)
	{
		float tempOverlap = yBeginOverlapT;
		yBeginOverlapT = yEndOverlapT;
		yEndOverlapT = tempOverlap;
	}
	if (zBeginOverlapT > zEndOverlapT)
	{
		float tempOverlap = zBeginOverlapT;
		zBeginOverlapT = zEndOverlapT;
		zEndOverlapT = tempOverlap;
	}

	if (xBeginOverlapT < yBeginOverlapT && xBeginOverlapT < zBeginOverlapT)
	{
			if (yBeginOverlapT < xEndOverlapT && zBeginOverlapT < xEndOverlapT)
			{
				if (yBeginOverlapT < zBeginOverlapT && zBeginOverlapT < yEndOverlapT)
				{
					result.m_impactDist = result.m_rayMaxLength * zBeginOverlapT;
					result.m_impactNormal = Vec3(0.f, 0.f, 1.f);
					result.m_didImpact = true;
					result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
				}
				if (zBeginOverlapT < yBeginOverlapT && yBeginOverlapT < zEndOverlapT)
				{
					result.m_impactDist = result.m_rayMaxLength * yBeginOverlapT;
					result.m_impactNormal = Vec3(0.f, 1.f, 0.f);
					result.m_didImpact = true;
					result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
				}
			}
	}

	if (yBeginOverlapT < zBeginOverlapT && yBeginOverlapT < xBeginOverlapT)
	{
		if (zBeginOverlapT < yEndOverlapT && xBeginOverlapT < yEndOverlapT)
		{
			if (xBeginOverlapT < zBeginOverlapT && zBeginOverlapT < xEndOverlapT)
			{
				result.m_impactDist = result.m_rayMaxLength * zBeginOverlapT;
				result.m_impactNormal = Vec3(0.f, 0.f, 1.f);
				result.m_didImpact = true;
				result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
			}
			if (zBeginOverlapT < xBeginOverlapT && xBeginOverlapT < zEndOverlapT)
			{
				result.m_impactDist = result.m_rayMaxLength * xBeginOverlapT;
				result.m_impactNormal = Vec3(1.f, 0.f, 0.f);
				result.m_didImpact = true;
				result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
			}
		}
		

	}

	if (zBeginOverlapT < yBeginOverlapT && zBeginOverlapT < xBeginOverlapT)
	{
		if (xBeginOverlapT < zEndOverlapT && yBeginOverlapT < zEndOverlapT)
		{
			if (xBeginOverlapT < yBeginOverlapT && yBeginOverlapT < xEndOverlapT)
			{
				result.m_impactDist = result.m_rayMaxLength * yBeginOverlapT;
				result.m_impactNormal = Vec3(0.f, 1.f, 0.f);
				result.m_didImpact = true;
				result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
			}
			if (yBeginOverlapT < xBeginOverlapT && xBeginOverlapT < yEndOverlapT)
			{
				result.m_impactDist = result.m_rayMaxLength * xBeginOverlapT;
				result.m_impactNormal = Vec3(1.f, 0.f, 0.f);
				result.m_didImpact = true;
				result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
			}
		}
	}

	if (zBeginOverlapT == xBeginOverlapT)
	{
		if (yBeginOverlapT < xEndOverlapT && yBeginOverlapT < zEndOverlapT)
		{
			result.m_impactDist = result.m_rayMaxLength * yBeginOverlapT;
			result.m_impactNormal = Vec3(0.f, 1.f, 0.f);
			result.m_didImpact = true;
			result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
		}
	}
	if (zBeginOverlapT == yBeginOverlapT)
	{
		if (xBeginOverlapT < zEndOverlapT && xBeginOverlapT < yEndOverlapT)
		{
			result.m_impactDist = result.m_rayMaxLength * xBeginOverlapT;
			result.m_impactNormal = Vec3(1.f, 0.f, 0.f);
			result.m_didImpact = true;
			result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
		}
	}
	if (xBeginOverlapT == yBeginOverlapT)
	{
		if (zBeginOverlapT < xEndOverlapT && zBeginOverlapT < yEndOverlapT)
		{
			result.m_impactDist = result.m_rayMaxLength * zBeginOverlapT;
			result.m_impactNormal = Vec3(0.f, 0.f, 1.f);
			result.m_didImpact = true;
			result.m_impactPos = result.m_rayStartPoint + (result.m_rayFwdNormal * result.m_impactDist);
		}
	}

	if (DotProduct3D(result.m_rayFwdNormal, result.m_impactNormal) > 0)
	{
		result.m_impactNormal *= -1.f;
	}

	return result;
}

void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation)
{
	float length = posToTransform.GetLength();
	float orientation = posToTransform.GetOrientationDegrees();
	length *= uniformScale;
	orientation += rotationDegrees;

	posToTransform.x = translation.x + (length * CosDegrees(orientation));
	posToTransform.y = translation.y + (length * SinDegrees(orientation));



}

void TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation)
{
	posToTransform = (posToTransform.x * iBasis) + (posToTransform.y * jBasis) + translation;
}

void TransformPositionXY3D(Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 const& xyTranslation)
{
	float length = posToTransform.GetLengthXY();
	float orientation = posToTransform.GetOrientationAboutZDegrees();
	length *= xyScale;
	orientation += zRotationDegrees;

	posToTransform.x = xyTranslation.x + (length * CosDegrees(orientation));
	posToTransform.y = xyTranslation.y + (length * SinDegrees(orientation));
}

void TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation)
{
	Vec2 xyVector = (posToTransform.x * iBasis) + (posToTransform.y * jBasis) + translation;
	posToTransform.x = xyVector.x;
	posToTransform.y = xyVector.y;
	
}

void TransformPosition3D(Vec3& posToTransform, Mat44 const& transform)
{
	Vec3 iBasis = transform.GetIBasis3D();
	Vec3 jBasis = transform.GetJBasis3D();
	Vec3 kBasis = transform.GetKBasis3D();
	Vec3 translation = transform.GetTranslation3D();

	Vec3 newPosition = (posToTransform.x * iBasis) + (posToTransform.y * jBasis) + (posToTransform.z * kBasis) + translation;
	posToTransform = newPosition;
}

Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec3 const& billboardScale)
{
	Mat44 billboardTransform;
	if (billboardType == BillboardType::FULL_FACING)
	{
		Vec3 iBasis = targetTransform.GetTranslation3D() - billboardPosition;
		Vec3 jBasis;
		Vec3 kBasis;
		iBasis = iBasis.GetNormalized();
		if (abs(DotProduct3D(iBasis, Vec3(0.f, 0.f, 1.f))) < .9999f)
		{
			jBasis = CrossProduct3D(Vec3(0.f, 0.f, 1.f), iBasis);
			jBasis = jBasis.GetNormalized();
			kBasis = CrossProduct3D(iBasis, jBasis);
		}
		else
		{
			kBasis = CrossProduct3D(iBasis, Vec3(0.f, 1.f, 0.f));
			kBasis = kBasis.GetNormalized();
			jBasis = CrossProduct3D(kBasis, iBasis);
		}

		billboardTransform = Mat44(iBasis, jBasis, kBasis, billboardPosition);

	}

	if (billboardType == BillboardType::WORLD_UP_FACING)
	{
		Vec3 iBasis = targetTransform.GetTranslation3D() - billboardPosition;
		iBasis.z = 0.f;
		iBasis = iBasis.GetNormalized();
		Vec3 kBasis = Vec3(0.f, 0.f, 1.f);
		Vec3 jBasis = CrossProduct3D(kBasis, iBasis);
		billboardTransform = Mat44(iBasis, jBasis, kBasis, billboardPosition);
	}
	if (billboardType == BillboardType::FULL_OPPOSING)
	{
		Vec3 iBasis = -targetTransform.GetIBasis3D();
		Vec3 jBasis = -targetTransform.GetJBasis3D();
		Vec3 kBasis = targetTransform.GetKBasis3D();
		billboardTransform = Mat44(iBasis, jBasis, kBasis, billboardPosition);
	}
	if (billboardType == BillboardType::WORLD_UP_OPPOSING)
	{
		Vec3 iBasis = -targetTransform.GetIBasis3D();
		iBasis.z = 0.f;
		iBasis = iBasis.GetNormalized();
		Vec3 kBasis = Vec3(0.f, 0.f, 1.f);
		Vec3 jBasis = CrossProduct3D(kBasis, iBasis);
		billboardTransform = Mat44(iBasis, jBasis, kBasis, billboardPosition);
	}

	billboardTransform.AppendScaleNonUniform3D(billboardScale);
	return billboardTransform;
}


