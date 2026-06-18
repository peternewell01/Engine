#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <cstdlib>


IntVec2::IntVec2(const IntVec2& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
}

IntVec2::IntVec2(int initialX, int initialY)
{
	x = initialX;
	y = initialY;
}

float IntVec2::GetLength() const
{
	float length = static_cast<float>((x * x) + (y * y));
	length = sqrtf(length);

	return length;
}

int IntVec2::GetTaxicabLength() const
{
	return abs(x) + abs(y);

}

int IntVec2::GetLengthSquared() const
{
	return ((x * x) + (y * y));
}

float IntVec2::GetOrientationRadians() const
{
	float orientation = atan2f(static_cast<float>(y), static_cast<float>(x));

	return orientation;
}

float IntVec2::GetOrientationDegrees() const
{
	float floatY = static_cast<float>(y);
	float floatX = static_cast<float>(x);
	float orientation = Atan2Degrees(floatY, floatX);
	return orientation;
}

IntVec2 const IntVec2::GetRotated90Degrees() const
{
	return IntVec2(-y, x);
}

IntVec2 const IntVec2::GetRotatedMinus90Degrees() const
{
	return IntVec2(y,-x);
}

void IntVec2::Rotate90Degrees()
{
	int temp = x;
	x = -y;
	y = temp;
}

void IntVec2::RotateMinus90Degrees()
{
	int temp = -x;
	x = y;
	y = temp;
}


void IntVec2::SetFromText(char const* stringToParseFrom)
{
	Strings numbersToParse = SplitStringOnDelimiter(stringToParseFrom, ',');
	GUARANTEE_OR_DIE(numbersToParse.size() == 2, "Invalid Data for IntVec2 initialization");

	x = static_cast<int>(atoi(numbersToParse[0].c_str()));
	y = static_cast<int>(atoi(numbersToParse[1].c_str()));
}

IntVec2 IntVec2::operator-(const IntVec2& vecToSubtract)
{
	return IntVec2(x - vecToSubtract.x, y - vecToSubtract.y);
}

void IntVec2::operator=(const IntVec2& copyFrom)
{
	x = copyFrom.x;
	y = copyFrom.y;
}

bool IntVec2::operator==(const IntVec2& compare)
{
	if (x == compare.x && y == compare.y)
	{
		return true;
	}
	else
	{
		return false;
	}
}


