#pragma once
#include "Game/Controller.hpp"
#include "Game/ActorHandle.hpp"
#include "Engine/Core/EventSystem.hpp"

class Map;

class AIController : public Controller
{
public:
	AIController(Map* theMap);

	void Update();
	void DamagedBy(ActorHandle const& handle);
	void QueueActionForBeat(std::string action);

public:
	ActorHandle m_targetedActor;
	std::vector<std::string> m_queuedActions;
};