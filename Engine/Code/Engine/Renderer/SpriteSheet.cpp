#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/Texture.hpp"


SpriteDefinition::SpriteDefinition(SpriteSheet const* spriteSheet, AABB2 uvs, int spriteIndex)
{
	m_spriteUVs = uvs;
	m_spriteIndex = spriteIndex;
	m_spriteSheet = spriteSheet;
}

void SpriteDefinition::GetUVs(Vec2& out_uvMins, Vec2& out_uvMaxs) const
{
	out_uvMins = m_spriteUVs.m_mins;
	out_uvMaxs = m_spriteUVs.m_maxs;
}

AABB2 SpriteDefinition::GetUVs() const
{
	return m_spriteUVs;
}

SpriteSheet SpriteDefinition::GetSpriteSheet() const
{
	return *m_spriteSheet;
}

void SpriteDefinition::SetSpriteIndex(int spriteIndex)
{
	m_spriteIndex = spriteIndex;
}

int SpriteDefinition::GetSpriteIndex() const
{
	return m_spriteIndex;
}

SpriteSheet::SpriteSheet(Texture& texture, IntVec2 spriteGridLayout)
	:m_texture(texture)
{
	int numSprites = spriteGridLayout.x * spriteGridLayout.y;
	m_spriteDefs.resize(numSprites);
	for (int spriteY = 0; spriteY < spriteGridLayout.y; ++spriteY)
	{
		for (int spriteX = 0; spriteX < spriteGridLayout.x; ++spriteX)
		{
			int spriteIndex = spriteX + spriteY * spriteGridLayout.x;
			SpriteDefinition& spriteDef = m_spriteDefs[spriteIndex];
			m_spriteDefs[spriteIndex].SetSpriteIndex(spriteIndex);
			float amountToMoveInU = static_cast<float>(m_texture.GetDimensions().x);
			float amountToMoveInV = static_cast<float>(m_texture.GetDimensions().y);
			amountToMoveInU = 1.f / (amountToMoveInU * 128.f);
			amountToMoveInU = 0.f;
			amountToMoveInV = 1.f / (amountToMoveInV * 128.f);
			
			spriteDef.m_spriteUVs.m_mins.x = static_cast<float>(spriteX) / static_cast<float>(spriteGridLayout.x) + amountToMoveInU;
			spriteDef.m_spriteUVs.m_mins.y = static_cast<float>((spriteGridLayout.y - spriteY) - 1) / static_cast<float>(spriteGridLayout.y) + amountToMoveInV;
			spriteDef.m_spriteUVs.m_maxs.x = static_cast<float>(spriteX + 1) / static_cast<float>(spriteGridLayout.x) - amountToMoveInU;
			spriteDef.m_spriteUVs.m_maxs.y = static_cast<float>(spriteGridLayout.y - spriteY) / static_cast<float>(spriteGridLayout.y) - amountToMoveInV;

		}
	}

}

Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}

int SpriteSheet::GetNumSprites() const
{
	return static_cast<int>(m_spriteDefs.size());
}

SpriteDefinition const& SpriteSheet::GetSpriteDef(int spriteIndex) const
{
	return m_spriteDefs[spriteIndex];
}

void SpriteSheet::GetUVs(Vec2& out_uvMins, Vec2& out_uvMaxs, int spriteIndex)
{
	SpriteDefinition spriteDef = m_spriteDefs[spriteIndex];
	out_uvMins = spriteDef.m_spriteUVs.m_mins;
	out_uvMaxs = spriteDef.m_spriteUVs.m_maxs;
}
