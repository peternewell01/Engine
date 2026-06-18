#pragma once
#include "Engine/Core/NamedStrings.hpp"

struct EventSystemConfig
{
	bool m_isEnabled = true;
};

typedef NamedStrings EventArgs;
typedef bool (*EventCallbackFunction)( EventArgs& args );
typedef std::vector<EventCallbackFunction> SubscriberList;

class EventSystem
{
public:
	EventSystem(EventSystemConfig const& config);
	~EventSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
	void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
	void FireEvent(std::string const& eventName, EventArgs& args);
	void FireEvent(std::string const& eventName);

	void GetAllEvents(std::vector<std::string>& out_EventNames);

protected:
	EventSystemConfig m_config;
	std::map<std::string, SubscriberList> m_subscribersByEventName;
};

void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
void FireEvent(std::string const& eventName, EventArgs& args);
void FireEvent(std::string const& eventName);