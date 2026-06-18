#pragma once
#include "Engine/Math/Vec3.hpp"

struct IntVec3
{
public:
	int x;
	int y;
	int z;

public:
	IntVec3() {};
	~IntVec3() {};
	explicit IntVec3(int initialX, int initialY, int initialZ);
	IntVec3(Vec3 const& copy);

	void operator=(IntVec3 const& copy);
	bool operator==(IntVec3 const& compare);
	void operator+(IntVec3 const& vecToAdd);
	void operator-(IntVec3 const& vecToSubtract);


};