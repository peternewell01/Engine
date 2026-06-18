#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

Rgba8::Rgba8(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
	r = red;
	g = green;
	b = blue;
	a = alpha;
}

void Rgba8::SetFromText(char const* stringToParseFrom)
{
	Strings numbersToParse = SplitStringOnDelimiter(stringToParseFrom, ',');
	GUARANTEE_OR_DIE(numbersToParse.size() > 2 && numbersToParse.size() < 5, "Invalid Data for Rgba8 initialization");

	if (numbersToParse.size() == 3)
	{
		r = static_cast<unsigned char>(atoi(numbersToParse[0].c_str()));
		g = static_cast<unsigned char>(atoi(numbersToParse[1].c_str()));
		b = static_cast<unsigned char>(atoi(numbersToParse[2].c_str()));
		a = 255;
	}
	if (numbersToParse.size() == 4)
	{
		r = static_cast<unsigned char>(atoi(numbersToParse[0].c_str()));
		g = static_cast<unsigned char>(atoi(numbersToParse[1].c_str()));
		b = static_cast<unsigned char>(atoi(numbersToParse[2].c_str()));
		a = static_cast<unsigned char>(atoi(numbersToParse[3].c_str()));
	}
}

void Rgba8::GetAsFloats(float* colorAsFloats)
{
	colorAsFloats[0] = RangeMap(static_cast<float>(r), 0.f, 255.f, 0.f, 1.f);
	colorAsFloats[1] = RangeMap(static_cast<float>(g), 0.f, 255.f, 0.f, 1.f);
	colorAsFloats[2] = RangeMap(static_cast<float>(b), 0.f, 255.f, 0.f, 1.f);
	colorAsFloats[3] = RangeMap(static_cast<float>(a), 0.f, 255.f, 0.f, 1.f);
}

Rgba8 Interpolate(Rgba8 start, Rgba8 end, float fractionToEnd)
{
	float r = Interpolate(start.r, end.r, fractionToEnd);
	float g = Interpolate(start.g, end.g, fractionToEnd);
	float b = Interpolate(start.b, end.b, fractionToEnd);
	float a = Interpolate(start.a, end.a, fractionToEnd);

	return Rgba8(static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), static_cast<unsigned char>(a));
}

Rgba8 Rgba8::Red(unsigned char alpha)
{
	return Rgba8(255, 0, 0, alpha);
}

Rgba8 Rgba8::Blue(unsigned char alpha)
{
	return Rgba8(0, 0, 255, alpha);
}

Rgba8 Rgba8::Green(unsigned char alpha)
{
	return Rgba8(0, 255, 0, alpha);
}

Rgba8 Rgba8::Purple(unsigned char alpha)
{
	return Rgba8(138, 0, 196, alpha);
}

Rgba8 Rgba8::Yellow(unsigned char alpha)
{
	return Rgba8(255, 255, 0, alpha);
}

Rgba8 Rgba8::White(unsigned char alpha)
{
	return Rgba8(255, 255, 255, alpha);
}

Rgba8 Rgba8::Orange(unsigned char alpha)
{
	return Rgba8(255, 127, 0, alpha);
}

Rgba8 Rgba8::Black(unsigned char alpha)
{
	return Rgba8(0,0,0, alpha);
}

Rgba8 Rgba8::Cyan(unsigned char alpha)
{
	return Rgba8(0, 255, 255, alpha);
}

Rgba8 Rgba8::GetGreyscaleFromFloat(float scale)
{
	unsigned char colorChar = DenormalizeByte(scale);
	return Rgba8(colorChar, colorChar, colorChar, 255);
}

