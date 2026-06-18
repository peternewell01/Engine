#pragma once
#include "Engine/Math/Vec2.hpp"
#include <string>

class InputSystem;
struct IntVec2;

struct WindowConfig
{
	bool		m_isEnabled = true;
	float		m_clientAspect = (16.f/9.f);
	std::string m_windowTitle = "Unnamed SD Application";
};


class Window
{
public:
	Window(WindowConfig const& config);
	~Window();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();
	Vec2 GetMousePositionUV();
	void* GetHWND() const;
	IntVec2 GetClientDimensions() const;
	bool IsWindowActive() const;

private:
	void CreateOSWindow();
	void RunMessagePump() const;

public:
	WindowConfig	m_config;
	void*			m_displayDeviceContext = 0;
	void*			m_windowHandle;
};