#define STB_IMAGE_IMPLEMENTATION // Exactly one .CPP (this Image.cpp) should #define this before #including stb_image.h
#include "Third Party/stb/stb_image.h"
#include "Engine/Core/Image.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

Image::Image()
{
	m_imageFilePath = " ";
	m_dimensions = IntVec2(0, 0);
	m_texelRgba8Data = { };
}

Image::~Image()
{
}

Image::Image(const char* imageFilePath)
{
	m_imageFilePath = imageFilePath;
	int bytesPerTexel = 0;

	stbi_set_flip_vertically_on_load(1);
	unsigned char* texelData = stbi_load(imageFilePath, &m_dimensions.x, &m_dimensions.y, &bytesPerTexel, 0);

	GUARANTEE_OR_DIE(texelData, "Could not load image");

	int numTexels = m_dimensions.x * m_dimensions.y;
	m_texelRgba8Data.resize(numTexels);

	for (int texelIndex = 0; texelIndex < numTexels; texelIndex++)
	{
		Rgba8& texel = m_texelRgba8Data[texelIndex];
		texel.r = texelData[ texelIndex * bytesPerTexel];
		texel.g = texelData[texelIndex * bytesPerTexel + 1];
		texel.b = texelData[texelIndex * bytesPerTexel + 2];
		texel.a = (bytesPerTexel == 3) ? 255 : texelData[texelIndex * bytesPerTexel + 3];
		
	}

	stbi_image_free(texelData);
}

Image::Image(IntVec2 size, Rgba8 color)
{
	m_dimensions = size;
	int numTexels = m_dimensions.x * m_dimensions.y;
	m_texelRgba8Data.resize(numTexels);
	for (int texelIndex = 0; texelIndex < numTexels; texelIndex++)
	{
			m_texelRgba8Data[texelIndex] = color;
	}
	
}

IntVec2 Image::GetDimensions() const
{
	return m_dimensions;
}

const std::string& Image::GetImageFilePath() const
{
	return m_imageFilePath;
}

const void* Image::GetRawData() const
{
	return m_texelRgba8Data.data();
}

Rgba8 Image::GetTexelColor(IntVec2 const& texelCoords)
{
	
	return m_texelRgba8Data[texelCoords.x + (GetDimensions().x * texelCoords.y)];
}
