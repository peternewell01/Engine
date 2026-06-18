#include "Engine/Math/SplineUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

float ComputeCubicBezier1D(float a, float b, float c, float d, float t)
{
	float lerpAB = Interpolate(a, b, t);
	float lerpBC = Interpolate(b, c, t);
	float lerpCD = Interpolate(c, d, t);
	float lerpABC = Interpolate(lerpAB, lerpBC, t);
	float lerpBCD = Interpolate(lerpBC, lerpCD, t);
	float lerpOfLerps = Interpolate(lerpABC, lerpBCD, t);
	return lerpOfLerps;
}

float ComputeQuinticBezier1D(float a, float b, float c, float d, float e, float f, float t)
{
	float lerpAB = Interpolate(a, b, t);
	float lerpBC = Interpolate(b, c, t);
	float lerpCD = Interpolate(c, d, t);
	float lerpDE = Interpolate(d, e, t);
	float lerpEF = Interpolate(e, f, t);
	
	float lerpABC = Interpolate(lerpAB, lerpBC, t);
	float lerpBCD = Interpolate(lerpBC, lerpCD, t);
	float lerpCDE = Interpolate(lerpCD, lerpDE, t);
	float lerpDEF = Interpolate(lerpDE, lerpEF, t);

	float lerpABCD = Interpolate(lerpABC, lerpBCD, t);
	float lerpBCDE = Interpolate(lerpBCD, lerpCDE, t);
	float lerpCDEF = Interpolate(lerpCDE, lerpDEF, t);
	
	float lerpABCDE = Interpolate(lerpABCD, lerpBCDE, t);
	float lerpBCDEF = Interpolate(lerpBCDE, lerpCDEF, t);

	float lerpOfLerps = Interpolate(lerpABCDE, lerpBCDEF, t);

	return lerpOfLerps;
}

float SmoothStart2(float t)
{
	return t * t;
}

float SmoothStart3(float t)
{
	float temp = t;
	for (int i = 0; i < 2; ++i)
	{
		t *= temp;
	}

	return t;
}

float SmoothStart4(float t)
{
	float temp = t;
	for (int i = 0; i < 3; ++i)
	{
		t *= temp;
	}

	return t;
}

float SmoothStart5(float t)
{
	float temp = t;
	for (int i = 0; i < 4; ++i)
	{
		t *= temp;
	}

	return t;
}

float SmoothStart6(float t)
{
	float temp = t;
	for (int i = 0; i < 5; ++i)
	{
		t *= temp;
	}

	return t;
}

float SmoothStop2(float t)
{
	float exponentialValue = 1.f - t;
	exponentialValue *= exponentialValue;

	return 1.f - exponentialValue;
}

float SmoothStop3(float t)
{
	float exponentialValue = 1 - t;
	float temp = exponentialValue;
	for (int i = 0; i < 2; ++i)
	{
		exponentialValue *= temp;
	}


	return 1 - exponentialValue;
}

float SmoothStop4(float t)
{
	float exponentialValue = 1 - t;
	float temp = exponentialValue;
	for (int i = 0; i < 3; ++i)
	{
		exponentialValue *= temp;
	}


	return 1 - exponentialValue;
}

float SmoothStop5(float t)
{
	float exponentialValue = 1 - t;
	float temp = exponentialValue;
	for (int i = 0; i < 4; ++i)
	{
		exponentialValue *= temp;
	}


	return 1 - exponentialValue;
}

float SmoothStop6(float t)
{
	float exponentialValue = 1 - t;
	float temp = exponentialValue;
	for (int i = 0; i < 5; ++i)
	{
		exponentialValue *= temp;
	}


	return 1 - exponentialValue;
}

float SmoothStep(float t)
{
	
	return Interpolate(SmoothStart2(t), SmoothStop2(t), t);
}

float SmootherStep(float t)
{
	return ComputeQuinticBezier1D(0.f, 0.f, 0.f, 1.f, 1.f, 1.f, t);
}

float Hesitate3(float t)
{
	return ComputeCubicBezier1D(0.f, 1.f, 0.f, 1.f, t);
}

float Hesitate5(float t)
{
	return ComputeQuinticBezier1D(0.f, 1.f, 0.f, 1.f, 0.f, 1.f, t);
}
