#pragma once
#include "Game/ActorHandle.hpp"

class Map;
class Actor;

class Controller
{
public:

	Controller(Map* currentMap);

	void Possess(ActorHandle handleToPossess);
	Actor* GetActor() const;

public:
	ActorHandle m_possessedHandle = ActorHandle::INVALID;
	Map* m_map;
};