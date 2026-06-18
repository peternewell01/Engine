#include "Engine/Renderer/SpriteAnimDefinition.hpp"
#include "Engine/Math/MathUtils.hpp"

SpriteAnimDefinition::SpriteAnimDefinition(SpriteSheet const& spriteSheet, float framesPerSecond, int startSpriteIndex, int endSpriteIndex, SpriteAnimPlaybackType playbackType)
	:m_spriteSheet(spriteSheet)
{
	m_framesPerSecond = framesPerSecond;
	m_startSpriteIndex = startSpriteIndex;
	m_endSpriteIndex = endSpriteIndex;
	m_playbackType = playbackType;
}

SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime(float seconds) const
{
	int frameIndex = 0;
	int frameDiff = m_endSpriteIndex - m_startSpriteIndex;
	if (m_playbackType == SpriteAnimPlaybackType::LOOP)
	{
		
		if (frameDiff == 0)
		{
			frameIndex = 0;
		}
		else
		{
			frameIndex = m_startSpriteIndex + (RoundDownToInt(m_framesPerSecond * seconds) % frameDiff);
		}
		
	}
	else if (m_playbackType == SpriteAnimPlaybackType::ONCE)
	{
		if (m_startSpriteIndex + (int)(m_framesPerSecond * seconds) < m_endSpriteIndex)
		{
			frameIndex = m_startSpriteIndex + RoundDownToInt(m_framesPerSecond * seconds);
		}
		else
		{
			frameIndex = m_endSpriteIndex;
		}
	}
	else if (m_playbackType == SpriteAnimPlaybackType::PINGPONG)
	{
		int numFrames = m_endSpriteIndex - m_startSpriteIndex;
		int totalFramesInPingPong = (numFrames * 2) - 1;

		int currentFrame = RoundDownToInt(m_framesPerSecond * seconds) % totalFramesInPingPong;
		if (currentFrame > numFrames)
		{
			currentFrame -= numFrames;
			int correctedFrame = m_endSpriteIndex - currentFrame;

			frameIndex = m_startSpriteIndex + correctedFrame;
		}
		else
		{
			frameIndex = m_startSpriteIndex + currentFrame;
		}
	}

	return m_spriteSheet.GetSpriteDef(frameIndex);
}

SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefByIndex(int spriteIndex) const
{
	return m_spriteSheet.GetSpriteDef(spriteIndex);
}
