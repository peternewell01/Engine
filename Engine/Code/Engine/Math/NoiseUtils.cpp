#include "Engine/Math/NoiseUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/SplineUtils.hpp"

unsigned int GetPseudoRandom1DNoiseUint(int position, unsigned int seed)
{
	unsigned int BIT_NOISE_1 = 3987324331; //11101101 10101001 10111101 10101011
	unsigned int BIT_NOISE_2 = 4145959249; //11110111 00011110 01010001 01010001
	unsigned int BIT_NOISE_3 = 3610892041; //11010111 00111001 11010111 00001001

	unsigned int unsignedPos = (unsigned int)position;
	unsignedPos *= BIT_NOISE_1;
	unsignedPos += seed;
	unsignedPos ^= (unsignedPos >> 15);
	unsignedPos += BIT_NOISE_2;
	unsignedPos ^= (unsignedPos >> 17);
	unsignedPos *= BIT_NOISE_3;
	unsignedPos ^= (unsignedPos >> 21);
	unsignedPos += seed;
	return unsignedPos;
}

float GetPseudoRandom1DNoiseZeroToOne(int index, unsigned int seed)
{
	double ONE_OVER_MAX_VALUE = (1.0 / (double)0xFFFFFFFF);
	return (float)(ONE_OVER_MAX_VALUE * (double)GetPseudoRandom1DNoiseUint(index, seed));
}

float GetPseudoRandom1DNoiseNegOneToOne(int index, unsigned int seed)
{
	double ONE_OVER_MAX_VALUE = (1.0 / (double)0x7FFFFFFF);
	return (float)(ONE_OVER_MAX_VALUE * (double)(int)GetPseudoRandom1DNoiseUint(index, seed));
}

unsigned int GetPseudoRandom2DNoiseUint(int positionX, int positionY, unsigned int seed)
{
	int LARGE_PRIME = 2130641021; // 01111110 11111111 00000000 01111101
	return GetPseudoRandom1DNoiseUint(positionX + (positionY * LARGE_PRIME), seed);
}

float GetPseudoRandom2DNoiseZeroToOne(int positionX, int positionY, unsigned int seed)
{
	double ONE_OVER_MAX_VALUE = (1.0 / (double)0xFFFFFFFF);
	return (float)(ONE_OVER_MAX_VALUE * (double)GetPseudoRandom2DNoiseUint(positionX, positionY, seed));
}

float GetPseudoRandom2DNoiseNegOneToOne(int positionX, int positionY, unsigned int seed)
{
	double ONE_OVER_MAX_VALUE = (1.0 / (double)0x7FFFFFFF);
	return (float)(ONE_OVER_MAX_VALUE * (double)(int)GetPseudoRandom2DNoiseUint(positionX, positionY, seed));
}

float GetLerped1DNoiseZeroToOne(float pos, unsigned int seed)
{
	int minimumPos = RoundDownToInt(pos);
	int maximumPos = minimumPos + 1;
	float fraction = pos - (float)minimumPos;

	float minNoise = GetPseudoRandom1DNoiseZeroToOne(minimumPos, seed);
	float maxNoise = GetPseudoRandom1DNoiseZeroToOne(maximumPos, seed);

	return Interpolate(minNoise, maxNoise, fraction);
}

float GetSmoothed1DNoiseZeroToOne(float pos, unsigned int seed)
{
	int minimumPos = RoundDownToInt(pos);
	int maximumPos = minimumPos + 1;
	float fraction = SmoothStep(pos - (float)minimumPos);

	float minNoise = GetPseudoRandom1DNoiseZeroToOne(minimumPos, seed);
	float maxNoise = GetPseudoRandom1DNoiseZeroToOne(maximumPos, seed);

	return Interpolate(minNoise, maxNoise, fraction);
}

float GetLerped1DNoiseNegOneToOne(float pos, unsigned int seed)
{
	int minimumPos = RoundDownToInt(pos);
	int maximumPos = minimumPos + 1;
	float fraction = pos - (float)minimumPos;

	float minNoise = GetPseudoRandom1DNoiseNegOneToOne(minimumPos, seed);
	float maxNoise = GetPseudoRandom1DNoiseNegOneToOne(maximumPos, seed);

	return Interpolate(minNoise, maxNoise, fraction);
}

float GetSmoothed1DNoiseNegOneToOne(float pos, unsigned int seed)
{
	int minimumPos = RoundDownToInt(pos);
	int maximumPos = minimumPos + 1;
	float fraction = SmoothStep(pos - (float)minimumPos);

	float minNoise = GetPseudoRandom1DNoiseNegOneToOne(minimumPos, seed);
	float maxNoise = GetPseudoRandom1DNoiseNegOneToOne(maximumPos, seed);

	return Interpolate(minNoise, maxNoise, fraction);
}

float GetLerped2DNoiseZeroToOne(float positionX, float positionY, unsigned int seed)
{
	int minimumXPos = RoundDownToInt(positionX);
	int maximumXPos = minimumXPos + 1;
	float fractionX = positionX - (float)minimumXPos;
	
	int minimumYPos = RoundDownToInt(positionY);
	int maximumYPos = minimumYPos + 1;
	float fractionY = positionY - (float)minimumYPos;

	float topLeftNoise = GetPseudoRandom2DNoiseZeroToOne(minimumXPos, maximumYPos, seed);
	float topRightNoise = GetPseudoRandom2DNoiseZeroToOne(maximumXPos, maximumYPos, seed);
	float bottomLeftNoise = GetPseudoRandom2DNoiseZeroToOne(minimumXPos, minimumYPos, seed);
	float bottomRightNoise = GetPseudoRandom2DNoiseZeroToOne(maximumXPos, minimumYPos, seed);

	float topNoiseValue = Interpolate(topLeftNoise, topRightNoise, fractionX);
	float bottomNoiseValue = Interpolate(bottomLeftNoise, bottomRightNoise, fractionX);

	return Interpolate(bottomNoiseValue, topNoiseValue, fractionY);

}

float GetSmoothed2DNoiseZeroToOne(float positionX, float positionY, unsigned int seed)
{
	int minimumXPos = RoundDownToInt(positionX);
	int maximumXPos = minimumXPos + 1;
	float fractionX = SmoothStep(positionX - (float)minimumXPos);

	int minimumYPos = RoundDownToInt(positionY);
	int maximumYPos = minimumYPos + 1;
	float fractionY = SmoothStep(positionY - (float)minimumYPos);

	float topLeftNoise = GetPseudoRandom2DNoiseZeroToOne(minimumXPos, maximumYPos, seed);
	float topRightNoise = GetPseudoRandom2DNoiseZeroToOne(maximumXPos, maximumYPos, seed);
	float bottomLeftNoise = GetPseudoRandom2DNoiseZeroToOne(minimumXPos, minimumYPos, seed);
	float bottomRightNoise = GetPseudoRandom2DNoiseZeroToOne(maximumXPos, minimumYPos, seed);

	float topNoiseValue = Interpolate(topLeftNoise, topRightNoise, fractionX);
	float bottomNoiseValue = Interpolate(bottomLeftNoise, bottomRightNoise, fractionX);

	return Interpolate(bottomNoiseValue, topNoiseValue, fractionY);
}

float GetLerped2DNoiseNegOneToOne(float positionX, float positionY, unsigned int seed)
{
	int minimumXPos = RoundDownToInt(positionX);
	int maximumXPos = minimumXPos + 1;
	float fractionX = positionX - (float)minimumXPos;

	int minimumYPos = RoundDownToInt(positionY);
	int maximumYPos = minimumYPos + 1;
	float fractionY = positionY - (float)minimumYPos;

	float topLeftNoise = GetPseudoRandom2DNoiseNegOneToOne(minimumXPos, maximumYPos, seed);
	float topRightNoise = GetPseudoRandom2DNoiseNegOneToOne(maximumXPos, maximumYPos, seed);
	float bottomLeftNoise = GetPseudoRandom2DNoiseNegOneToOne(minimumXPos, minimumYPos, seed);
	float bottomRightNoise = GetPseudoRandom2DNoiseNegOneToOne(maximumXPos, minimumYPos, seed);

	float topNoiseValue = Interpolate(topLeftNoise, topRightNoise, fractionX);
	float bottomNoiseValue = Interpolate(bottomLeftNoise, bottomRightNoise, fractionX);

	return Interpolate(bottomNoiseValue, topNoiseValue, fractionY);
}

float GetSmoothed2DNoiseNegOneToOne(float positionX, float positionY, unsigned int seed)
{
	int minimumXPos = RoundDownToInt(positionX);
	int maximumXPos = minimumXPos + 1;
	float fractionX = SmoothStep(positionX - (float)minimumXPos);

	int minimumYPos = RoundDownToInt(positionY);
	int maximumYPos = minimumYPos + 1;
	float fractionY = SmoothStep(positionY - (float)minimumYPos);

	float topLeftNoise = GetPseudoRandom2DNoiseNegOneToOne(minimumXPos, maximumYPos, seed);
	float topRightNoise = GetPseudoRandom2DNoiseNegOneToOne(maximumXPos, maximumYPos, seed);
	float bottomLeftNoise = GetPseudoRandom2DNoiseNegOneToOne(minimumXPos, minimumYPos, seed);
	float bottomRightNoise = GetPseudoRandom2DNoiseNegOneToOne(maximumXPos, minimumYPos, seed);

	float topNoiseValue = Interpolate(topLeftNoise, topRightNoise, fractionX);
	float bottomNoiseValue = Interpolate(bottomLeftNoise, bottomRightNoise, fractionX);

	return Interpolate(bottomNoiseValue, topNoiseValue, fractionY);
}
