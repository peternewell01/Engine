#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"


BitmapFont::BitmapFont(char const* fontFilePathWithNoExtension, Texture& fontTexture)
		  :m_fontSpriteSheet(fontTexture, IntVec2(16,16))
		  ,m_fontFilePathWithNoExtension(fontFilePathWithNoExtension)
{
	
}

Texture& BitmapFont::GetTexture()
{
	return m_fontSpriteSheet.GetTexture();
}



void BitmapFont::AddVertsForText2D(std::vector<Vertex>& verts, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 const& tint, float cellAspectScale)
{
	
	for (int textCharacter = 0; textCharacter < (int) text.size(); ++textCharacter)
	{
		int charUnicode = text[textCharacter];
		float cellAspect = GetGlyphAspect(charUnicode) * cellAspectScale;
		float cellWidth = cellHeight * cellAspect;
		Vec2 uvMins;
		Vec2 uvMaxs;
		m_fontSpriteSheet.GetUVs(uvMins, uvMaxs, text[textCharacter]);
		Vec2 localMins = textMins + Vec2(cellWidth * textCharacter, 0);
		Vec2 localMaxs = localMins + Vec2(cellWidth, cellHeight);
		AddVertsForAABB2(verts, localMins, localMaxs, tint, AABB2(uvMins, uvMaxs));
	}
}

void BitmapFont::AddVertsForTextInBox2D(std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 const& tint, float cellAspectScale, Vec2 alignment, TextBoxMode mode, int maxGlyphsToDraw)
{
	Vec2 paragraphMins;
	float boxWidth = box.m_maxs.x - box.m_mins.x;
	float boxHeight = box.m_maxs.y - box.m_mins.y;
	Strings linesToDraw = SplitStringOnDelimiter(text, '\n');

	float paragraphHeight = cellHeight * static_cast<float>(linesToDraw.size());
	float paragraphWidth = GetMaxParagraphWidth(cellHeight, linesToDraw, cellAspectScale);
	
	float paragraphScale = 1.f;

	if (mode == TextBoxMode::SHRINK_TO_FIT)
	{
		float heightScale = 1.f;
		float widthScale = 1.f;
		if (paragraphHeight > boxHeight)
		{
			heightScale = boxHeight / paragraphHeight;
		}
		if (paragraphWidth > boxWidth)
		{
			widthScale = boxWidth / paragraphWidth;
		}

		paragraphScale = (heightScale < widthScale) ? heightScale : widthScale;
	}

	cellHeight *= paragraphScale;
	paragraphHeight *= paragraphScale;
	paragraphWidth *= paragraphScale;

	float remainingXSpace = boxWidth - paragraphWidth;
	float remainingYSpace = boxHeight - paragraphHeight;

	paragraphMins.x = box.m_mins.x + (alignment.x * remainingXSpace);
	paragraphMins.y = box.m_mins.y + (alignment.y * remainingYSpace);

	Vec2 paragraphMaxs = paragraphMins + Vec2(paragraphWidth, paragraphHeight);
	
	for (int line = 0; line < (int)linesToDraw.size(); ++line)
	{
		Vec2 lineMins;
		
		float localRemainingXSpace = paragraphWidth - GetTextWidth(cellHeight, linesToDraw[line], cellAspectScale);

		lineMins.x = paragraphMins.x + (alignment.x * localRemainingXSpace);
		lineMins.y = (paragraphMaxs.y - cellHeight) - (line * cellHeight);

		if (line == maxGlyphsToDraw)
		{
			break;
		}
		AddVertsForText2D(verts, lineMins, cellHeight, linesToDraw[line], tint, cellAspectScale);
	}
}

void BitmapFont::AddVertsForText3DAtOriginXForward(std::vector<Vertex>& verts, float cellHeight, std::string const& text, Rgba8 const& tint, float cellAspect, Vec2 const& alignment, int maxGlyphsToDraw)
{
	std::string worldText;
	if ((int)text.size() > maxGlyphsToDraw)
	{
		worldText = text.substr(0, maxGlyphsToDraw);
	}
	else
	{
		worldText = text;
	}
	AddVertsForText2D(verts, Vec2(0.f, 0.f), cellHeight, worldText, tint, cellAspect);
	Mat44 transformationMatrix = Mat44(Vec3(1.f, 0.f, 0.f), Vec3(0.f, 1.f, 0.f), Vec3(0.f, 0.f, 1.f), Vec3(0.f, 0.f, 0.f));
	transformationMatrix.AppendZRotation(90.f);
	transformationMatrix.AppendXRotation(90.f);
	float textWidth = GetTextWidth(cellHeight, worldText, cellAspect);
	transformationMatrix.AppendTranslation3D(Vec3(-textWidth * alignment.x, -cellHeight * alignment.y, 0.f));

	TransformVertexArray3D(verts, transformationMatrix);
}



float BitmapFont::GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale)
{
	float paragraphWidth = 0.f;
	for (int textCharacter = 0; textCharacter < (int)text.size(); ++textCharacter)
	{
		int charUnicode = text[textCharacter];
		float cellAspect = GetGlyphAspect(charUnicode) * cellAspectScale;
		float cellWidth = cellHeight * cellAspect;
		paragraphWidth += cellWidth;
	}

	return paragraphWidth;
}

float BitmapFont::GetMaxParagraphWidth(float cellHeight, Strings const& paragraph, float cellAspectScale)
{
	float paragraphLength = 0.f;
	for (int line = 0; line < (int)paragraph.size(); ++line)
	{
		float lineLength = GetTextWidth(cellHeight, paragraph[line], cellAspectScale);
		if (lineLength > paragraphLength)
		{
			paragraphLength = lineLength;
		}
	}

	return paragraphLength;
}

float BitmapFont::GetGlyphAspect(int glyphUnicode) const
{
	(void)(glyphUnicode);
	return m_defaultCellAspect;
}
