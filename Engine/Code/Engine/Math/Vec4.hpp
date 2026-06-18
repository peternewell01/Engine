#pragma once

struct Vec4
{
public:
	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 0.f;

public:
	Vec4() {}
	Vec4(float xValue, float yValue, float zValue, float wValue);
	Vec4(Vec4 const& copy);
	~Vec4() = default;

	bool operator==(Vec4 const& vecToCompare);

	void operator=(Vec4 const& copy);
};