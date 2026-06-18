#pragma once
#include "Engine/Audio/AudioSystem.hpp"

class MusicManager;

extern MusicManager* g_musicManager;

class MusicManager
{
public:
	MusicManager() = default;

	void UpdateBeats();
	float GetBeatsFloat();
	float GetFractionToNextBeat();
	float GetMusicTimeSeconds();
	void StopMusic();

	SoundPlaybackID m_music;
	SoundPlaybackID m_nextTrack;
	SoundPlaybackID* m_currentTrack = &m_music;
	int m_beatsLastFrame = 0;
	float m_offset = -.05f;
	float m_gameBPM = 0.f;
};