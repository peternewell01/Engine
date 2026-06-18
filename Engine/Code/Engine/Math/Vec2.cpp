#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <cstdlib>
//#include "Engine/Core/EngineCommon.hpp"



//Accessors
float Vec2::GetLength() const
{
	float vectorXComponent = x * x;
	float vectorYComponent = y * y;
	float vectorLength = vectorXComponent + vectorYComponent;
	vectorLength = sqrtf(vectorLength);
	return vectorLength;
}


float Vec2::GetLengthSquared() const
{
	float vectorXComponent = x * x;
	float vectorYComponent = y * y;
	float vectorLength = vectorXComponent + vectorYComponent;
	return vectorLength;
}

float Vec2::GetOrientationDegrees() const
{
	return Atan2Degrees(y,x);
}

float Vec2::GetOrientationRadians() const
{
	return atan2f(y,x);
}

Vec2 const Vec2::GetRotatedBy90Degrees() const
{
	Vec2 temp = Vec2(-y, x);
	return temp;
}

Vec2 const Vec2::GetRotatedByMinus90Degrees() const
{
	Vec2 temp = Vec2(y, -x);
	return temp;
}

Vec2 const Vec2::GetRotatedByDegrees(float rotationDegrees) const
{
	float orientation = Atan2Degrees(y, x);
	orientation += rotationDegrees;
	float length = sqrtf((x*x) + (y*y));

	
	
	Vec2 temp = Vec2((length * CosDegrees(orientation)), (length * SinDegrees(orientation)));
	return temp;
}

Vec2 const Vec2::GetRotatedByRadians(float rotationRadians) const
{
	float orientation = atan2f(y, x);
	orientation += rotationRadians;
	float length = sqrtf((x * x) + (y * y));



	Vec2 temp = Vec2((length * cosf(orientation)), (length * sinf(orientation)));
	return temp;
}



Vec2 const Vec2::GetNormalized() const
{
	if(GetLength() > 0){
	 Vec2 temp = Vec2(x / GetLength(), y/ GetLength());
	 
	
	return temp;
	}
	else
	{
		return Vec2(0,0);
	}
}

Vec2 const Vec2::GetReflected(Vec2 const& normalOfSurfaceToReflectOffOf) const
{
	
	float surfaceNormalMagnitude = DotProduct2D(Vec2(x,y), normalOfSurfaceToReflectOffOf);
	Vec2 surfaceNormalVector = surfaceNormalMagnitude * normalOfSurfaceToReflectOffOf;
	Vec2 surfaceTangentVector = Vec2(x,y) - surfaceNormalVector;
	surfaceNormalVector *= -1;

	return surfaceNormalVector + surfaceTangentVector;
}

Vec2 const Vec2::GetClamped(float maxLength) const
{
	float length = GetLength();

	if (length > maxLength) {

		return GetNormalized() * maxLength;

	}
	else {

		return Vec2(x,y);
	}
}


void Vec2::SetOrientationDegrees(float newOrientationDegrees)
{
	
	
	float length = sqrtf((x * x) + (y * y));

	x = length * CosDegrees(newOrientationDegrees);
	y = length * SinDegrees(newOrientationDegrees);

}

void Vec2::SetOrientationRadians(float newOrientationRadians)
{
	
	float length = sqrtf((x * x) + (y * y));

	x = length * cosf(newOrientationRadians);
	y = length * sinf(newOrientationRadians);
}

void Vec2::SetPolarDegrees(float newOrientationDegrees, float newLength)
{
	x = newLength * CosDegrees(newOrientationDegrees);
	y = newLength * SinDegrees(newOrientationDegrees);
}

void Vec2::SetPolarRadians(float newOrientationRadians, float newLength)
{
	x = newLength * cosf(newOrientationRadians);
	y = newLength * sinf(newOrientationRadians);
}

void Vec2::Rotate90Degrees()
{
	float temp = x;
	x = -y;
	y = temp;
}

void Vec2::RotateMinus90Degrees()
{
	float temp = x;
	x = y;
	y = -temp;
}

void Vec2::RotateDegrees(float rotationDegrees)
{
	float orientation = Atan2Degrees(y, x);
	orientation += rotationDegrees;
	float length = sqrtf((x * x) + (y * y));

	x = length * CosDegrees(orientation);
	y = length * SinDegrees(orientation);
}

void Vec2::RotateRadians(float rotationRadians)
{
	float orientation = atan2f(y, x);
	orientation += rotationRadians;
	float length = sqrtf((x * x) + (y * y));

	x = length * cosf(orientation);
	y = length * sinf(orientation);
}

void Vec2::SetLength(float newLength)
{
	*this = GetNormalized() * newLength;
}

void Vec2::ClampLength(float maxLength)
{
	float length = GetLength();
	if (length > maxLength) {
		SetLength(maxLength);
	}
}

void Vec2::Normalize()
{
	float length = GetLength();
	if(length > 0){
	x /= length;
	y /= length;
	}
}

void Vec2::Reflect(Vec2 const& normalOfSurfaceToReflectOffOf)
{
	float surfaceNormalMagnitude =DotProduct2D(Vec2(x,y), normalOfSurfaceToReflectOffOf);
	Vec2 surfaceNormalVector = surfaceNormalMagnitude * normalOfSurfaceToReflectOffOf;
	Vec2 surfaceTangentVector = Vec2(x,y) - surfaceNormalVector;
	surfaceNormalVector *= -1;
	Vec2 reflectedVector = surfaceNormalVector + surfaceTangentVector;

	x = reflectedVector.x;
	y = reflectedVector.y;
	
}

float Vec2::NormalizeAndGetPreviousLength()
{
	float length = GetLength();
	if (length > 0) {
		x /= length;
		y /= length;
	}
	return length;
}

void Vec2::SetFromText(char const* stringToParseFrom)
{
	Strings numbersToParse = SplitStringOnDelimiter(stringToParseFrom, ',');
	GUARANTEE_OR_DIE(numbersToParse.size() == 2, "Invalid data for Vec2 initialization");

	x = static_cast<float>(atof(numbersToParse[0].c_str()));
	y = static_cast<float>(atof(numbersToParse[1].c_str()));
}

Vec2 const Vec2::MakeFromPolarDegrees(float orientationDegrees, float length /*= 1.f*/)
{
	Vec2 cartesianCoordinates;
	cartesianCoordinates.x = length * CosDegrees(orientationDegrees);
	cartesianCoordinates.y = length * SinDegrees(orientationDegrees);

	return cartesianCoordinates;
}

Vec2 const Vec2::MakeFromPolarRadians(float orientationRadians, float length /*= 1.f*/)
{
	Vec2 cartesianCoordinates;
	cartesianCoordinates.x = length * cosf(orientationRadians);
	cartesianCoordinates.y = length * sinf(orientationRadians);
	return cartesianCoordinates;
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( Vec2 const& copy )
	: x(copy.x)
	, y(copy.y)
{
}

Vec2::Vec2( IntVec2 const& copyFrom )
	: x(static_cast<float>(copyFrom.x))
	, y(static_cast<float>(copyFrom.y))
{
}


//-----------------------------------------------------------------------------------------------
Vec2::Vec2( float initialX, float initialY )
	: x( initialX )
	, y( initialY )
{
}



//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator + ( Vec2 const& vecToAdd ) const
{
	return Vec2( x + vecToAdd.x, y + vecToAdd.y);
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-( Vec2 const& vecToSubtract ) const
{
	return Vec2( x - vecToSubtract.x, y - vecToSubtract.y );
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator-() const
{
	return Vec2(-x, -y);
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( float uniformScale ) const
{
	return Vec2(x * uniformScale, y * uniformScale);
}


//------------------------------------------------------------------------------------------------
Vec2 const Vec2::operator*( Vec2 const& vecToMultiply ) const
{
	return Vec2( x * vecToMultiply.x, y * vecToMultiply.y );
}


//-----------------------------------------------------------------------------------------------
Vec2 const Vec2::operator/( float inverseScale ) const
{
	return Vec2( x / inverseScale, y / inverseScale );
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator+=( Vec2 const& vecToAdd )
{
	x += vecToAdd.x;
	y += vecToAdd.y;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator-=( Vec2 const& vecToSubtract )
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;

}


//-----------------------------------------------------------------------------------------------
void Vec2::operator*=( const float uniformScale )
{
	x *= uniformScale;
	y *= uniformScale;

}


//-----------------------------------------------------------------------------------------------
void Vec2::operator/=( const float uniformDivisor )
{
	x /= uniformDivisor;
	y /= uniformDivisor;
}


//-----------------------------------------------------------------------------------------------
void Vec2::operator=( Vec2 const& copyFrom )
{
	x = copyFrom.x;
	y = copyFrom.y;
}


//-----------------------------------------------------------------------------------------------
Vec2 const operator*( float uniformScale, Vec2 const& vecToScale )
{
	return Vec2(vecToScale * uniformScale);
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator==( Vec2 const& compare ) const
{
	if (x == compare.x && y == compare.y) {
		return true;
	}
	else
	{
		return false;
	}
	
}


//-----------------------------------------------------------------------------------------------
bool Vec2::operator!=( Vec2 const& compare ) const
{
	if (x != compare.x || y != compare.y) {
		return true;
	}
	else
	{
		return false;
	}
	
}



