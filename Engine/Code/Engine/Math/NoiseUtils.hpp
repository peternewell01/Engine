#pragma once

//Noise Generation
unsigned int GetPseudoRandom1DNoiseUint(int position, unsigned int seed = 0);
float GetPseudoRandom1DNoiseZeroToOne(int index, unsigned int seed = 0);
float GetPseudoRandom1DNoiseNegOneToOne(int index, unsigned int seed = 0);

unsigned int GetPseudoRandom2DNoiseUint(int positionX, int positionY, unsigned int seed = 0);
float GetPseudoRandom2DNoiseZeroToOne(int positionX, int positionY, unsigned int seed = 0);
float GetPseudoRandom2DNoiseNegOneToOne(int positionX, int positionY, unsigned int seed = 0);

//Noise Operations
float GetLerped1DNoiseZeroToOne(float pos, unsigned int seed = 0);
float GetSmoothed1DNoiseZeroToOne(float pos, unsigned int seed = 0);
float GetLerped1DNoiseNegOneToOne(float pos, unsigned int seed = 0);
float GetSmoothed1DNoiseNegOneToOne(float pos, unsigned int seed = 0);

float GetLerped2DNoiseZeroToOne(float positionX, float positionY, unsigned int seed = 0);
float GetSmoothed2DNoiseZeroToOne(float positionX, float positionY, unsigned int seed = 0);
float GetLerped2DNoiseNegOneToOne(float positionX, float positionY, unsigned int seed = 0);
float GetSmoothed2DNoiseNegOneToOne(float positionX, float positionY, unsigned int seed = 0);