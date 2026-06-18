#include "Engine/Math/RandomNumberGenerator.hpp"
#include <cstdlib>

int RandomNumberGenerator::RollRandomIntLessThan(int maxNotInclusive)
{
	int randomInt = rand() % maxNotInclusive;
	return randomInt;
}

int RandomNumberGenerator::RollRandomIntInRange(int minInclusive, int maxInclusive)
{
	

	return minInclusive + (rand() % (maxInclusive - minInclusive + 1));
}

float RandomNumberGenerator::RollRandomFloatZeroToOne()
{
	float randomFloat = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
	return randomFloat;
}

float RandomNumberGenerator::RollRandomFloatInRange(float minInclusive, float maxInclusive)
{
	return minInclusive + (static_cast<float>(rand()) / (static_cast<float>(RAND_MAX) / (maxInclusive - minInclusive)));
}

