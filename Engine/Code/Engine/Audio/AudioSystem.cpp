#include "Engine/Audio/AudioSystem.hpp"
#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
// To disable audio entirely (and remove requirement for fmod.dll / fmod64.dll) for any game,
//	#define ENGINE_DISABLE_AUDIO in your game's Code/Game/EngineBuildPreferences.hpp file.
//
// Note that this #include is an exception to the rule "engine code doesn't know about game code".
//	Purpose: Each game can now direct the engine via #defines to build differently for that game.
//	Downside: ALL games must now have this Code/Game/EngineBuildPreferences.hpp file.
//
// SD1 NOTE: THIS MEANS *EVERY* GAME MUST HAVE AN EngineBuildPreferences.hpp FILE IN ITS CODE/GAME FOLDER!!
#if defined( ENGINE_DISABLE_AUDIO )
#pragma message( "AudioSystem disabled in EngineBuildPreferences.hpp" )
AudioSystem::AudioSystem( AudioConfig const& config ) : m_config( config ) {}
AudioSystem::~AudioSystem() {}
void AudioSystem::Startup() {}
void AudioSystem::Shutdown() {}
void AudioSystem::BeginFrame() {}
void AudioSystem::EndFrame() {}
#else
#pragma message( "AudioSystem (FMOD) enabled in EngineBuildPreferences.hpp" )


//-----------------------------------------------------------------------------------------------
// Link in the appropriate FMOD static library (32-bit or 64-bit)
//
#if defined( _WIN64 )
#pragma comment( lib, "Third Party/fmod/fmod64_vc.lib" )
#else
#pragma comment( lib, "Third Party/fmod/fmod_vc.lib" )
#endif


//-----------------------------------------------------------------------------------------------
// Initialization code based on example from "FMOD Studio Programmers API for Windows"
//
AudioSystem::AudioSystem( AudioConfig const& config )
	: m_config( config )
	, m_fmodSystem( nullptr )
{
}


//-----------------------------------------------------------------------------------------------
AudioSystem::~AudioSystem()
{
}


//------------------------------------------------------------------------------------------------
void AudioSystem::Startup()
{
	FMOD_RESULT result;
	result = FMOD::System_Create( &m_fmodSystem );
	ValidateResult( result );

	result = m_fmodSystem->init( 512, FMOD_INIT_3D_RIGHTHANDED, nullptr );
	ValidateResult( result );
}


//------------------------------------------------------------------------------------------------
void AudioSystem::Shutdown()
{
	FMOD_RESULT result = m_fmodSystem->release();
	ValidateResult( result );

	m_fmodSystem = nullptr; // #Fixme: do we delete/free the object also, or just do this?
}


//-----------------------------------------------------------------------------------------------
void AudioSystem::BeginFrame()
{
	m_fmodSystem->update();
}


//-----------------------------------------------------------------------------------------------
void AudioSystem::EndFrame()
{
}


//-----------------------------------------------------------------------------------------------
SoundID AudioSystem::CreateOrGetSound( const std::string& soundFilePath, AudioPlayMode playMode )
{
	std::map< std::string, SoundID >::iterator found = m_registeredSoundIDs.find( soundFilePath );
	if( found != m_registeredSoundIDs.end() )
	{
		return found->second;
	}
	else
	{
		FMOD::Sound* newSound = nullptr;
		if (playMode == AudioPlayMode::MODE_2D)
		{
			m_fmodSystem->createSound(soundFilePath.c_str(), FMOD_DEFAULT, nullptr, &newSound);
		}
		if (playMode == AudioPlayMode::MODE_3D)
		{
			m_fmodSystem->createSound(soundFilePath.c_str(), FMOD_3D, nullptr, &newSound);
		}
		if( newSound )
		{
			SoundID newSoundID = m_registeredSounds.size();
			m_registeredSoundIDs[ soundFilePath ] = newSoundID;
			m_registeredSounds.push_back( newSound );
			return newSoundID;
		}
	}

	return MISSING_SOUND_ID;
}


//-----------------------------------------------------------------------------------------------
SoundPlaybackID AudioSystem::StartSound( SoundID soundID, bool isLooped, float volume, float balance, float speed, bool isPaused )
{
	size_t numSounds = m_registeredSounds.size();
	if( soundID < 0 || soundID >= numSounds )
		return MISSING_SOUND_ID;

	FMOD::Sound* sound = m_registeredSounds[ soundID ];
	if( !sound )
		return MISSING_SOUND_ID;

	FMOD::Channel* channelAssignedToSound = nullptr;
	m_fmodSystem->playSound( sound, nullptr, true, &channelAssignedToSound );
	if( channelAssignedToSound )
	{
		int loopCount = isLooped ? -1 : 0;
		unsigned int playbackMode = isLooped ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
		float frequency;
		channelAssignedToSound->setMode(playbackMode);
		channelAssignedToSound->getFrequency( &frequency );
		channelAssignedToSound->setFrequency( frequency * speed );
		channelAssignedToSound->setVolume( volume );
		channelAssignedToSound->setPan( balance );
		channelAssignedToSound->setLoopCount( loopCount );
		channelAssignedToSound->setPaused( isPaused );
	}

	return (SoundPlaybackID) channelAssignedToSound;
}

SoundPlaybackID AudioSystem::StartSoundOnDelay(SoundID soundID, float delay, bool isLooped, float volume, float balance, float speed, bool isPaused)
{
	size_t numSounds = m_registeredSounds.size();
	if (soundID < 0 || soundID >= numSounds)
		return MISSING_SOUND_ID;

	FMOD::Sound* sound = m_registeredSounds[soundID];
	if (!sound)
		return MISSING_SOUND_ID;

	FMOD::Channel* channelAssignedToSound = nullptr;
	m_fmodSystem->playSound(sound, nullptr, true, &channelAssignedToSound);
	
	if (channelAssignedToSound)
	{
		int loopCount = isLooped ? -1 : 0;
		unsigned int playbackMode = isLooped ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
		float frequency;
		channelAssignedToSound->setMode(playbackMode);
		channelAssignedToSound->getFrequency(&frequency);
		channelAssignedToSound->setFrequency(frequency * speed);
		channelAssignedToSound->setVolume(volume);
		channelAssignedToSound->setPan(balance);
		channelAssignedToSound->setLoopCount(loopCount);
		unsigned long long dspClock;
		channelAssignedToSound->getDSPClock(nullptr, &dspClock);
		unsigned long long endTime = dspClock + static_cast<unsigned long long>(delay * frequency);
		channelAssignedToSound->setDelay(endTime, 0);
		channelAssignedToSound->setPaused(isPaused);
	}

	return (SoundPlaybackID)channelAssignedToSound;
}

SoundPlaybackID AudioSystem::StartSoundAt(SoundID soundID, Vec3 const& soundPosition, bool isLooped, float volume, float balance, float speed, bool isPaused)
{
	size_t numSounds = m_registeredSounds.size();
	if (soundID < 0 || soundID >= numSounds)
		return MISSING_SOUND_ID;

	FMOD::Sound* sound = m_registeredSounds[soundID];
	if (!sound)
		return MISSING_SOUND_ID;

	FMOD::Channel* channelAssignedToSound = nullptr;
	m_fmodSystem->playSound(sound, nullptr, true, &channelAssignedToSound);
	if (channelAssignedToSound)
	{
		int loopCount = isLooped ? -1 : 0;
		unsigned int playbackMode = isLooped ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF + FMOD_3D;
		float frequency;
		channelAssignedToSound->setMode(playbackMode);
		channelAssignedToSound->getFrequency(&frequency);
		channelAssignedToSound->setFrequency(frequency * speed);
		channelAssignedToSound->setVolume(volume);
		channelAssignedToSound->setPan(balance);
		channelAssignedToSound->setLoopCount(loopCount);
		channelAssignedToSound->setPaused(isPaused);
		if (IsPlaying((SoundPlaybackID)channelAssignedToSound))
		{
			FMOD_VECTOR* soundPos = new FMOD_VECTOR;
			soundPos->x = -soundPosition.y;
			soundPos->y = soundPosition.z;
			soundPos->z = -soundPosition.x;
			FMOD_VECTOR* soundVel = new FMOD_VECTOR;
			soundVel->x = 0.f;
			soundVel->y = 0.f;
			soundVel->z = 0.f;
			channelAssignedToSound->set3DAttributes(soundPos, soundVel);
		}
		
	}

	return (SoundPlaybackID)channelAssignedToSound;
}


//-----------------------------------------------------------------------------------------------
void AudioSystem::StopSound( SoundPlaybackID soundPlaybackID )
{
	if( soundPlaybackID == MISSING_SOUND_ID )
	{
		ERROR_RECOVERABLE( "WARNING: attempt to stop sound on missing sound playback ID!" );
		return;
	}

	FMOD::Channel* channelAssignedToSound = (FMOD::Channel*) soundPlaybackID;
	channelAssignedToSound->stop();
}


//-----------------------------------------------------------------------------------------------
// Volume is in [0,1]
//
void AudioSystem::SetSoundPlaybackVolume( SoundPlaybackID soundPlaybackID, float volume )
{
	if( soundPlaybackID == MISSING_SOUND_ID )
	{
		ERROR_RECOVERABLE( "WARNING: attempt to set volume on missing sound playback ID!" );
		return;
	}

	FMOD::Channel* channelAssignedToSound = (FMOD::Channel*) soundPlaybackID;
	channelAssignedToSound->setVolume( volume );
}


//-----------------------------------------------------------------------------------------------
// Balance is in [-1,1], where 0 is L/R centered
//
void AudioSystem::SetSoundPlaybackBalance( SoundPlaybackID soundPlaybackID, float balance )
{
	if( soundPlaybackID == MISSING_SOUND_ID )
	{
		ERROR_RECOVERABLE( "WARNING: attempt to set balance on missing sound playback ID!" );
		return;
	}

	FMOD::Channel* channelAssignedToSound = (FMOD::Channel*) soundPlaybackID;
	channelAssignedToSound->setPan( balance );
}


//-----------------------------------------------------------------------------------------------
// Speed is frequency multiplier (1.0 == normal)
//	A speed of 2.0 gives 2x frequency, i.e. exactly one octave higher
//	A speed of 0.5 gives 1/2 frequency, i.e. exactly one octave lower
//
void AudioSystem::SetSoundPlaybackSpeed( SoundPlaybackID soundPlaybackID, float speed )
{
	if( soundPlaybackID == MISSING_SOUND_ID )
	{
		ERROR_RECOVERABLE( "WARNING: attempt to set speed on missing sound playback ID!" );
		return;
	}

	FMOD::Channel* channelAssignedToSound = (FMOD::Channel*) soundPlaybackID;
	float frequency;
	FMOD::Sound* currentSound = nullptr;
	channelAssignedToSound->getCurrentSound( &currentSound );
	if( !currentSound )
		return;

	int ignored = 0;
	currentSound->getDefaults( &frequency, &ignored );
	channelAssignedToSound->setFrequency( frequency * speed );
}

void AudioSystem::SetNumListeners(int numListeners)
{
	m_fmodSystem->set3DNumListeners(numListeners);
}


void AudioSystem::UpdateListener(int listenerIndex, Vec3 const& listenerPosition, Vec3 const& listenerFwd, Vec3 const& listenerUp)
{
	FMOD_VECTOR* listenerPos = new FMOD_VECTOR;
	listenerPos->x = -listenerPosition.y;
	listenerPos->y = listenerPosition.z;
	listenerPos->z = -listenerPosition.x;
	FMOD_VECTOR* listenerVel = new FMOD_VECTOR;
	listenerVel->x = 0.f;
	listenerVel->y = 0.f;
	listenerVel->z = 0.f;
	FMOD_VECTOR* fwd = new FMOD_VECTOR;
	fwd->x = -listenerFwd.y;
	fwd->y = listenerFwd.z;
	fwd->z = -listenerFwd.x;
	FMOD_VECTOR* up = new FMOD_VECTOR;
	up->x = -listenerUp.y;
	up->y = listenerUp.z;
	up->z = -listenerUp.x;

	m_fmodSystem->set3DListenerAttributes(listenerIndex, listenerPos, listenerVel, fwd, up);
}

void AudioSystem::SetSoundPosition(SoundPlaybackID soundPlaybackID, Vec3 const& soundPosition)
{
	FMOD::Channel* channel = (FMOD::Channel*)soundPlaybackID;

	FMOD_VECTOR* newPos = new FMOD_VECTOR;
	newPos->x = -soundPosition.y;
	newPos->y = soundPosition.z;
	newPos->z = -soundPosition.x;
	FMOD_VECTOR* vel = new FMOD_VECTOR;
	vel->x = 0.f;
	vel->y = 0.f;
	vel->z = 0.f;
	channel->set3DAttributes(newPos, vel);
}

bool AudioSystem::IsPlaying(SoundPlaybackID soundPlaybackID)
{
	FMOD::Channel* channel = (FMOD::Channel*)soundPlaybackID;
	bool playing = false;
	channel->isPlaying(&playing);
	return playing;
}

float AudioSystem::GetPlaybackTimeSeconds(SoundPlaybackID soundPlaybackID)
{
	FMOD::Channel* channel = (FMOD::Channel*)soundPlaybackID;
	unsigned long long dspClock;
	unsigned long long parentClock;
	channel->getDSPClock(&dspClock, &parentClock);
	int frequency = 0;
	m_fmodSystem->getSoftwareFormat(&frequency, nullptr, nullptr );
// 	FMOD::Sound* sound;
// 	channel->getCurrentSound(&sound);
// 
// 	int priority;
// 	sound->getDefaults(&frequency, &priority);

	float playbackTimeSeconds = dspClock / (float)frequency;

	return playbackTimeSeconds;
}

unsigned long long AudioSystem::GetSoundLength(SoundID sound)
{
	FMOD::Sound* soundToCheck = m_registeredSounds[sound];

	if (soundToCheck)
	{
		unsigned int length;
		soundToCheck->getLength(&length, FMOD_TIMEUNIT_PCM);
		return length;
	}

	return 0;
}

float AudioSystem::GetChannelSampleRate(SoundPlaybackID sound)
{
	FMOD::Channel* channel = (FMOD::Channel*)sound;
	float frequency = 0.f;
	channel->getFrequency(&frequency);
	return frequency;
}

//-----------------------------------------------------------------------------------------------
void AudioSystem::ValidateResult( FMOD_RESULT result )
{
	if( result != FMOD_OK )
	{
		ERROR_RECOVERABLE( Stringf( "Engine/Audio SYSTEM ERROR: Got error result code %i - error codes listed in fmod_common.h\n", (int) result ) );
	}
}


#endif // !defined( ENGINE_DISABLE_AUDIO )
