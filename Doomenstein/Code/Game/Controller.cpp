#include "Game/Controller.hpp"
#include "Game/Map.hpp"
#include "Game/Actor.hpp"

Controller::Controller(Map* currentMap)
{
	m_map = currentMap;
}

void Controller::Possess(ActorHandle handleToPossess)
{
	m_possessedHandle = handleToPossess;
}

Actor* Controller::GetActor() const
{
	return m_map->GetActorByHandle(m_possessedHandle);
}
