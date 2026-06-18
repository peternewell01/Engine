#pragma once

struct Rgba8 {
public:
	unsigned char r = 0;
	unsigned char g = 0;
	unsigned char b = 0;
	unsigned char a = 0;
public:
	Rgba8() = default;
	Rgba8(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
	~Rgba8() = default;

	void SetFromText(char const* stringToParseFrom);
	void GetAsFloats(float* colorAsFloats);

	static Rgba8 Red(unsigned char alpha);
	static Rgba8 Blue(unsigned char alpha);
	static Rgba8 Green(unsigned char alpha);
	static Rgba8 Purple(unsigned char alpha);
	static Rgba8 Yellow(unsigned char alpha);
	static Rgba8 White(unsigned char alpha);
	static Rgba8 Orange(unsigned char alpha);
	static Rgba8 Black(unsigned char alpha);
	static Rgba8 Cyan(unsigned char alpha);
	static Rgba8 GetGreyscaleFromFloat(float scale);
};

Rgba8 Interpolate(Rgba8 start, Rgba8 end, float fractionToEnd);