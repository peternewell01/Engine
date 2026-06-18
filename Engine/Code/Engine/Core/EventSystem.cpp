#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/Engine.hpp"

EventSystem::EventSystem(EventSystemConfig const& config)
	:m_config(config)
{
}

EventSystem::~EventSystem()
{
}

void EventSystem::Startup()
{
	
}

void EventSystem::Shutdown()
{
	m_subscribersByEventName.clear();
	
}

void EventSystem::BeginFrame()
{

}

void EventSystem::EndFrame()
{

}

void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	m_subscribersByEventName[eventName].push_back(functionPtr);
}

void EventSystem::UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	for (int eventFunction = 0; eventFunction < (int)m_subscribersByEventName[eventName].size(); ++eventFunction)
	{
		if (m_subscribersByEventName[eventName][eventFunction] == functionPtr)
		{
			m_subscribersByEventName[eventName][eventFunction] = nullptr;
		}
	}
}

void EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	bool isConsumed = false;
	for (int eventFunction = 0; eventFunction < (int)m_subscribersByEventName[eventName].size(); ++eventFunction)
	{
		if (m_subscribersByEventName[eventName][eventFunction] != nullptr)
		{
			isConsumed = m_subscribersByEventName[eventName][eventFunction](args);
		}
		if (isConsumed)
		{
			break;
		}
	}
}

void EventSystem::FireEvent(std::string const& eventName)
{
	EventArgs args;
	this->FireEvent(eventName, args);
}

void EventSystem::GetAllEvents(std::vector<std::string>& out_EventNames)
{
	std::map<std::string, SubscriberList>::const_iterator iterator = m_subscribersByEventName.begin();
	for (int eventIndex = 0; eventIndex < (int)m_subscribersByEventName.size(); ++eventIndex)
	{
		out_EventNames.push_back(iterator->first);
		iterator++;
	}
}

void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	if (g_engine->m_eventSystem != nullptr)
	{
		g_engine->m_eventSystem->SubscribeEventCallbackFunction(eventName, functionPtr);
	}
}

void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	if (g_engine->m_eventSystem != nullptr)
	{
		g_engine->m_eventSystem->UnsubscribeEventCallbackFunction(eventName, functionPtr);
	}
}

void FireEvent(std::string const& eventName, EventArgs& args)
{
	if (g_engine->m_eventSystem != nullptr)
	{
		g_engine->m_eventSystem->FireEvent(eventName, args);
	}
}

void FireEvent(std::string const& eventName)
{
	if (g_engine->m_eventSystem != nullptr)
	{
		g_engine->m_eventSystem->FireEvent(eventName);
	}
}
