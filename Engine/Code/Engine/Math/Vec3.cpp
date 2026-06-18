#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <cstdlib>

Vec3::Vec3(float initialX, float initialY, float initialZ) {
	x = initialX;
	y = initialY;
	z = initialZ;
}

float Vec3::GetLength() const
{
	float length = sqrtf((x * x) + (y * y) + (z * z));
	return length;
}

float Vec3::GetLengthXY() const
{
	float length = sqrtf((x * x) + (y * y));
	return length;
}

float Vec3::GetLengthSquared() const
{
	float length = (x * x) + (y * y) + (z * z);
	return length;
}

float Vec3::GetLengthXYSquared() const
{
	float length = (x * x) + (y * y);
	return length;
}

float Vec3::GetOrientationAboutZDegrees() const
{
	float orientation = Atan2Degrees(y,x);
	return orientation;
}

float Vec3::GetOrientationAboutZRadians() const
{
	float orientation = atan2f(y, x);
	return orientation;
}

Vec3 Vec3::GetRotatedAboutZDegrees(float rotationDegreesAboutZ) const
{
	float orientation = GetOrientationAboutZDegrees();
	orientation += rotationDegreesAboutZ;
	float length = sqrtf((x * x) + (y * y));


	Vec3 temp = Vec3((length * CosDegrees(orientation)), (length * SinDegrees(orientation)), z);
	return temp;
}

Vec3 Vec3::GetRotatedAboutZRadians(float rotationRadiansAboutZ) const
{
	float orientation = GetOrientationAboutZRadians();
	orientation += rotationRadiansAboutZ;
	float length = sqrtf((x * x) + (y * y));


	Vec3 temp = Vec3(length * cosf(orientation), length * sinf(orientation), z);
	return temp;
}

Vec3 Vec3::GetClampedToMaxLength(float maxLength) const
{

	float length = GetLength();
	if (length > maxLength) {
		Vec3 temp = GetNormalized() * maxLength;
		return temp;
	}
	else {
		return Vec3(x,y,z);
	}
	
}

Vec3 Vec3::GetNormalized() const
{
	Vec3 temp = Vec3(x / GetLength(), y / GetLength(), z / GetLength());
	return temp;
}




void Vec3::SetFromText(char const* stringToParseFrom)
{
	Strings numbersToParse = SplitStringOnDelimiter(stringToParseFrom, ',');
	GUARANTEE_OR_DIE(numbersToParse.size() == 3, "Invalid data for Vec3 initialization");

	x = static_cast<float>(atof(numbersToParse[0].c_str()));
	y = static_cast<float>(atof(numbersToParse[1].c_str()));
	z = static_cast<float>(atof(numbersToParse[2].c_str()));
}

const Vec3 Vec3::MakeFromPolarRadians(float pitchRadians, float yawRadians, float length)
{
	Vec3 newVector = Vec3(cosf(yawRadians) * cosf(pitchRadians) * length, cosf(pitchRadians) * sinf(yawRadians) * length, -sinf(pitchRadians));
	return newVector;
}

const Vec3 Vec3::MakeFromPolarDegrees(float pitchDegrees, float yawDegrees, float length)
{
	return Vec3(CosDegrees(yawDegrees) * CosDegrees(pitchDegrees) * length, CosDegrees(pitchDegrees) * SinDegrees(yawDegrees) * length, -SinDegrees(pitchDegrees) * length);
}

bool Vec3::operator==(Vec3 const& compare) const
{
	if (x == compare.x && y == compare.y && z == compare.z) {
		return true;
	}
	else {
		return false;
	}
}

bool Vec3::operator!=(Vec3 const& compare) const
{
	if (x != compare.x || y != compare.y || z != compare.z) {
		return true;
	}
	else {
		return false;
	}
}


Vec3 const Vec3::operator+(Vec3 const& vecToAdd) const
{
	return Vec3(x + vecToAdd.x, y + vecToAdd.y, z + vecToAdd.z);
}


Vec3 const Vec3::operator-(Vec3 const& vecToSubtract) const
{
	return Vec3(x - vecToSubtract.x, y - vecToSubtract.y, z - vecToSubtract.z);
}


Vec3 const Vec3::operator-() const
{
	return Vec3(-x,-y,-z);
}


Vec3 const Vec3::operator*(float uniformScale) const
{
	Vec3 temp = Vec3(x * uniformScale, y * uniformScale, z * uniformScale);
	return temp;
}

Vec3 const Vec3::operator*(Vec3 const& vecToMultiply) const
{
	return Vec3(x * vecToMultiply.x, y * vecToMultiply.y, z * vecToMultiply.z);

}

Vec3 const Vec3::operator/(float inverseScale) const
{
	return Vec3(x / inverseScale, y / inverseScale, z / inverseScale);
}

void Vec3::operator+=(Vec3 const& vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}

void Vec3::operator-=(Vec3 const& vecToSubtract)
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}

void Vec3::operator*=(const float uniformScale)
{
	x *= uniformScale;
	y *= uniformScale;
	z *= uniformScale;
}

void Vec3::operator/=(const float uniformDivisor)
{
	x /= uniformDivisor;
	y /= uniformDivisor;
	z /= uniformDivisor;
}

void Vec3::operator=(Vec3 const& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
	z = copyFrom.z;
}

Vec3 const operator*(float uniformScale, Vec3 const& vecToScale) 
{
	
	return Vec3(vecToScale * uniformScale);

}












