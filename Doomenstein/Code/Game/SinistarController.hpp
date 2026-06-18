#pragma once
#include "Game/Controller.hpp"
#include "Game/ActorHandle.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Math/Vec3.hpp"

class Map;
class Timer;

class SinistarController : public Controller
{
public:
	
	SinistarController(Map* theMap);

	void Update();
	void Render() const;
	void CallLightning(Vec3 const& pos);
	void CallFriends();
	void CallRing();
	void Roar();

	void QueueActionForBeat(std::string const& action);
	void PopulateStrikePositions();
	void TriggerStrikes();

public:
	ActorHandle m_targetedActor = ActorHandle::INVALID;
	std::vector<std::string> m_queuedActions;
	Timer* attackTimer = nullptr;
	std::vector<Vec3> m_positionsToStrike;
};