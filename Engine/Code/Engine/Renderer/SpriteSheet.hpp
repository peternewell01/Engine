#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include <vector>

class Texture;
class SpriteDefinition;

class SpriteSheet
{
public:
	explicit SpriteSheet(Texture& texture, IntVec2 spriteGridLayout);

	Texture& GetTexture() const;
	int GetNumSprites() const;
	SpriteDefinition const& GetSpriteDef(int spriteIndex) const;
	void GetUVs(Vec2& out_uvMins, Vec2& out_uvMaxs, int spriteIndex);

protected:
	Texture& m_texture;
	std::vector<SpriteDefinition> m_spriteDefs;
};

class SpriteDefinition
{
public:
	SpriteDefinition() = default;
	explicit SpriteDefinition(SpriteSheet const* spriteSheet, AABB2 uvs, int spriteIndex);
	void GetUVs(Vec2& out_uvMins, Vec2& out_uvMaxs ) const;
	AABB2 GetUVs() const;
	SpriteSheet GetSpriteSheet() const;
	void SetSpriteIndex(int spriteIndex);
	int GetSpriteIndex() const;
	
	AABB2 m_spriteUVs;

protected:
	

	int m_spriteIndex = 0;
	SpriteSheet const* m_spriteSheet = nullptr;

};