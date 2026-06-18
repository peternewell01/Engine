#include "Engine/Math/Vec4.hpp"

Vec4::Vec4(float xValue, float yValue, float zValue, float wValue)
{
	x = xValue;
	y = yValue;
	z = zValue;
	w = wValue;
}

Vec4::Vec4(Vec4 const& copy)
{
	x = copy.x;
	y = copy.y;
	z = copy.z;
	w = copy.w;
}

void Vec4::operator=(Vec4 const& copy)
{
	x = copy.x;
	y = copy.y;
	z = copy.z;
	w = copy.w;
}

bool Vec4::operator==(Vec4 const& vecToCompare)
{
	if (x == vecToCompare.x && y == vecToCompare.y && z == vecToCompare.z && w == vecToCompare.w)
	{
		return true;
	}
	else
	{
		return false;
	}
}

