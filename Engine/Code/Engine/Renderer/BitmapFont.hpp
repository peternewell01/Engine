#pragma once
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Core/StringUtils.hpp"
#include <string>

enum class TextBoxMode
{
	OVERRUN,
	SHRINK_TO_FIT,
	NUM
};

class BitmapFont
{
	friend class Renderer;

private:
	BitmapFont(char const* fontFilePathWithNoExtension, Texture& fontTexture);

public:
	Texture& GetTexture();

	void AddVertsForText2D(std::vector<Vertex>& verts, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 const& tint=Rgba8::White(255), float cellAspect = 1.f);
	void AddVertsForTextInBox2D(std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 const& tint = Rgba8::White(255), float cellAspectScale = 1.f, Vec2 alignment = Vec2(.5f, .5f), TextBoxMode mode=TextBoxMode::SHRINK_TO_FIT, int maxGlyphsToDraw = 99999);
	void AddVertsForText3DAtOriginXForward(std::vector<Vertex>& verts, float cellHeight, std::string const& text, Rgba8 const& tint = Rgba8::White(255), float cellAspect = 1.f, Vec2 const& alignment = Vec2(0.5f, 0.5f), int maxGlyphsToDraw = 999);
	float GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale = 1.f);
	float GetMaxParagraphWidth(float cellHeight, Strings const& paragraph, float cellAspectScale);

protected:
	float GetGlyphAspect(int glyphUnicode) const;

protected:
	std::string m_fontFilePathWithNoExtension;
	SpriteSheet m_fontSpriteSheet;
	float m_defaultCellAspect = 1.f;
};