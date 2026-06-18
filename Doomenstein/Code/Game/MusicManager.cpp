#include "Game/MusicManager.hpp"
#include "Game/Map.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/NamedStrings.hpp"

MusicManager* g_musicManager = new MusicManager();

void MusicManager::UpdateBeats()
{
	float musicPlaybackTime = GetMusicTimeSeconds();
	float beatsPerSecond = m_gameBPM / 60.f;


	int beats = RoundDownToInt(beatsPerSecond * musicPlaybackTime);
	if (beats != m_beatsLastFrame)
	{
		SoundID metronomeSound = g_engine->m_audioSystem->CreateOrGetSound(g_gameConfigBlackboard.GetValue("buttonClickSound", ""));
		g_engine->m_audioSystem->StartSound(metronomeSound, false, .01f);
		FireEvent("Beat");

	}
	m_beatsLastFrame = beats;
}

float MusicManager::GetBeatsFloat()
{
	float musicPlaybackTime = GetMusicTimeSeconds();
	float beatsPerSecond = m_gameBPM / 60.f;


	float beats = beatsPerSecond * musicPlaybackTime;
	return beats;
}

float MusicManager::GetFractionToNextBeat()
{
	return fmodf( GetBeatsFloat(), 1.f );
	//return beatFraction;
}

float MusicManager::GetMusicTimeSeconds()
{
	float musicPlaybackTime = g_engine->m_audioSystem->GetPlaybackTimeSeconds(*m_currentTrack);
	musicPlaybackTime += m_offset;
	return musicPlaybackTime;
}

void MusicManager::StopMusic()
{
	g_engine->m_audioSystem->StopSound(m_music);
	g_engine->m_audioSystem->StopSound(m_nextTrack);
}
