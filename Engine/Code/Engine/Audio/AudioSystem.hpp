#pragma once


//-----------------------------------------------------------------------------------------------
#include "Third Party/fmod/fmod.hpp"
#include "Game/EngineBuildPreferences.hpp"
#include <string>
#include <vector>
#include <map>
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
typedef size_t SoundID;
typedef size_t SoundPlaybackID;
constexpr size_t MISSING_SOUND_ID = (size_t)(-1); // for bad SoundIDs and SoundPlaybackIDs



//-----------------------------------------------------------------------------------------------
class AudioSystem;


//------------------------------------------------------------------------------------------------
struct AudioConfig
{
#if defined( ENGINE_DISABLE_AUDIO )
	bool		m_isEnabled = false;
#else
	bool		m_isEnabled = true;
#endif
};

enum class AudioPlayMode
{
	MODE_3D,
	MODE_2D,
	NUM
};


/////////////////////////////////////////////////////////////////////////////////////////////////
class AudioSystem
{
public:
	AudioSystem( AudioConfig const& config );
	virtual ~AudioSystem();

public:
	void						Startup();
	void						Shutdown();
	virtual void				BeginFrame();
	virtual void				EndFrame();

#if !defined( ENGINE_DISABLE_AUDIO )
	virtual SoundID				CreateOrGetSound( std::string const& soundFilePath, AudioPlayMode playMode = AudioPlayMode::MODE_2D);
	virtual SoundPlaybackID		StartSound( SoundID soundID, bool isLooped=false, float volume=1.f, float balance=0.0f, float speed=1.0f, bool isPaused=false );
	virtual SoundPlaybackID		StartSoundOnDelay(SoundID soundID, float delay, bool isLooped = false, float volume=1.f, float balance=0.0f, float speed=1.0f, bool isPaused=false);
	virtual SoundPlaybackID		StartSoundAt(SoundID soundID, Vec3 const& soundPosition, bool isLooped = false, float volume = 1.f, float balance = 0.f, float speed = 1.f, bool isPaused = false);
	virtual void				StopSound( SoundPlaybackID soundPlaybackID );
	virtual void				SetSoundPlaybackVolume( SoundPlaybackID soundPlaybackID, float volume );	// volume is in [0,1]
	virtual void				SetSoundPlaybackBalance( SoundPlaybackID soundPlaybackID, float balance );	// balance is in [-1,1], where 0 is L/R centered
	virtual void				SetSoundPlaybackSpeed( SoundPlaybackID soundPlaybackID, float speed );		// speed is frequency multiplier (1.0 == normal)
	void						SetNumListeners(int numListeners);
	void						UpdateListener(int listenerIndex, Vec3 const& listenerPosition, Vec3 const& listenerFwd, Vec3 const& listenerUp);
	virtual void				SetSoundPosition(SoundPlaybackID soundPlaybackID, Vec3 const& soundPosition);
	bool						IsPlaying(SoundPlaybackID soundPlaybackID);
	float						GetPlaybackTimeSeconds(SoundPlaybackID soundPlaybackID);
	unsigned long long			GetSoundLength(SoundID sound);
	float						GetChannelSampleRate(SoundPlaybackID sound);

	virtual void				ValidateResult( FMOD_RESULT result );

protected:
	FMOD::System*						m_fmodSystem;
	std::map< std::string, SoundID >	m_registeredSoundIDs;
	std::vector< FMOD::Sound* >			m_registeredSounds;
#endif // !defined( ENGINE_DISABLE_AUDIO )
	AudioConfig							m_config;
};

