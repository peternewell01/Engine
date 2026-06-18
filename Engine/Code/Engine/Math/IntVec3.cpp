#include "Engine/Math/IntVec3.hpp"

IntVec3::IntVec3(int initialX, int initialY, int initialZ)
{
	x = initialX;
	y = initialY;
	z = initialZ;
}

IntVec3::IntVec3(Vec3 const& copy)
{
	x = static_cast<int>(copy.x);
	y = static_cast<int>(copy.y);
	z = static_cast<int>(copy.z);
}

void IntVec3::operator+(IntVec3 const& vecToAdd)
{
	x += vecToAdd.x;
	y += vecToAdd.y;
	z += vecToAdd.z;
}

void IntVec3::operator-(IntVec3 const& vecToSubtract)
{
	x -= vecToSubtract.x;
	y -= vecToSubtract.y;
	z -= vecToSubtract.z;
}

bool IntVec3::operator==(IntVec3 const& compare)
{
	if (x == compare.x && y == compare.y && z == compare.z)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void IntVec3::operator=(IntVec3 const& copy)
{
	x = copy.x;
	y = copy.y;
	z = copy.z;
}

