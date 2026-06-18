
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned char const KEYCODE_F1 = VK_F1;
unsigned char const KEYCODE_F2 = VK_F2;
unsigned char const KEYCODE_F3 = VK_F3;
unsigned char const KEYCODE_F4 = VK_F4;
unsigned char const KEYCODE_F5 = VK_F5;
unsigned char const KEYCODE_F6 = VK_F6;
unsigned char const KEYCODE_F7 = VK_F7;
unsigned char const KEYCODE_F8 = VK_F8;
unsigned char const KEYCODE_F9 = VK_F9;
unsigned char const KEYCODE_F10 = VK_F10;
unsigned char const KEYCODE_F11 = VK_F11;
unsigned char const KEYCODE_ESC = VK_ESCAPE;
unsigned char const KEYCODE_UPARROW = VK_UP;
unsigned char const KEYCODE_DOWNARROW = VK_DOWN;
unsigned char const KEYCODE_LEFTARROW = VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW = VK_RIGHT;
unsigned char const KEYCODE_RMB = VK_RBUTTON;
unsigned char const KEYCODE_LMB = VK_LBUTTON;
unsigned char const KEYCODE_ACCENT = VK_OEM_3;
unsigned char const KEYCODE_BACK = VK_BACK;
unsigned char const KEYCODE_ENTER = VK_RETURN;
unsigned char const KEYCODE_DELETE = VK_DELETE;
unsigned char const KEYCODE_HOME = VK_HOME;
unsigned char const KEYCODE_END = VK_END;
unsigned char const KEYCODE_INSERT = VK_INSERT;
unsigned char const KEYCODE_SHIFT = VK_SHIFT;
unsigned char const KEYCODE_LEFTBRACKET = VK_OEM_4;
unsigned char const KEYCODE_RIGHTBRACKET = VK_OEM_6;


InputSystem::InputSystem(InputConfig const& config)
{
	m_config = config;
}

InputSystem::~InputSystem()
{
	
}

void InputSystem::Startup()
{
	SubscribeEventCallbackFunction("KeyPressed", KeyPressed);
	SubscribeEventCallbackFunction("KeyReleased", KeyReleased);
}

void InputSystem::Shutdown()
{

}

void InputSystem::BeginFrame()
{
	for (int controllerIdx = 0; controllerIdx < NUM_XBOX_CONTROLLERS; controllerIdx++)
	{
		m_controllers[controllerIdx].CheckConnectedState();
	}

	POINT cursorPoint;
	LPPOINT mousePos = &cursorPoint;
	GetCursorPos(mousePos);
	ScreenToClient((HWND)g_engine->m_window->GetHWND(), mousePos);
	IntVec2 newCursorPos = IntVec2(mousePos->x, mousePos->y);
	if (m_cursorState.m_cursorMode == CursorMode::FPS)
	{

		while (ShowCursor(false) >= 0);

		m_cursorState.m_cursorClientDelta = newCursorPos - m_cursorState.m_cursorClientPosAtLastFrame;

		IntVec2 clientHalfDimensions = g_engine->m_window->GetClientDimensions();
		clientHalfDimensions.x /= 2;
		clientHalfDimensions.y /= 2;

		POINT centerPoint;
		LPPOINT clientCenterPos = &centerPoint; 
		clientCenterPos->x = clientHalfDimensions.x;
		clientCenterPos->y = clientHalfDimensions.y;
		ClientToScreen((HWND)g_engine->m_window->GetHWND(), clientCenterPos);
		SetCursorPos(clientCenterPos->x, clientCenterPos->y);
	}

	if (m_cursorState.m_cursorMode == CursorMode::POINTER)
	{
		m_cursorState.m_cursorClientDelta = IntVec2(0, 0);
		
		while (ShowCursor(true) < 0);
	}
	m_cursorState.m_cursorClientPosition = newCursorPos;
	
	POINT cursorPointAtLastFrame;
	LPPOINT mousePosAtLastFrame = &cursorPointAtLastFrame;
	GetCursorPos(mousePosAtLastFrame);
	ScreenToClient((HWND)g_engine->m_window->GetHWND(), mousePosAtLastFrame);
	m_cursorState.m_cursorClientPosAtLastFrame = IntVec2(mousePosAtLastFrame->x, mousePosAtLastFrame->y);
}

void InputSystem::EndFrame()
{
	for (int keyStateIndex = 0; keyStateIndex < NUM_KEYCODES; keyStateIndex++)
	{
		m_keyStates[keyStateIndex].m_wasKeyBeingPressed = m_keyStates[keyStateIndex].m_isKeyBeingPressed;
	}
	
}

void InputSystem::Update()
{
	for (int keyIndex = 0; keyIndex < NUM_KEYCODES; keyIndex++) {
		if (IsKeyDown(static_cast<unsigned char>(keyIndex))) {
			m_keyStates[keyIndex].m_isKeyBeingPressed = true;
	 	}
	 	else
 		{
			m_keyStates[keyIndex].m_isKeyBeingPressed = false;
 		}
	 }

	for (int controllerIdx = 0; controllerIdx < NUM_XBOX_CONTROLLERS; controllerIdx++)
	{
		m_controllers[controllerIdx].Update();
	}

	
}

bool InputSystem::WasKeyJustPressed(unsigned char keyCode)
{
	if (m_keyStates[keyCode].m_isKeyBeingPressed && !m_keyStates[keyCode].m_wasKeyBeingPressed)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool InputSystem::WasKeyJustReleased(unsigned char keyCode)
{
	if (m_keyStates[keyCode].m_wasKeyBeingPressed && !m_keyStates[keyCode].m_isKeyBeingPressed)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool InputSystem::IsKeyDown(unsigned char keyCode)
{
	return m_keyStates[keyCode].m_isKeyBeingPressed;
}

void InputSystem::HandleKeyPressed(unsigned char keyCode)
{
	m_keyStates[keyCode].m_isKeyBeingPressed = true;
}

void InputSystem::HandleKeyReleased(unsigned char keyCode)
{
	m_keyStates[keyCode].m_isKeyBeingPressed = false;
}

bool InputSystem::KeyPressed(EventArgs& args)
{
	unsigned char asKey = (unsigned char)args.GetValue("KeyCode", -1);
	g_engine->m_inputSystem->HandleKeyPressed(asKey);
	return false;
}

bool InputSystem::KeyReleased(EventArgs& args)
{
	unsigned char asKey = (unsigned char)args.GetValue("KeyCode", -1);
	g_engine->m_inputSystem->HandleKeyReleased(asKey);
	return false;
}

XboxController const& InputSystem::GetController(int controllerID)
{
	return m_controllers[controllerID];
}

void InputSystem::SetCursorMode(CursorMode cursor)
{
	m_cursorState.m_cursorMode = cursor;
}

Vec2 InputSystem::GetCursorClientDelta() const
{
	return Vec2(m_cursorState.m_cursorClientDelta);
}

Vec2 InputSystem::GetCursorClientPos() const
{
	return Vec2(m_cursorState.m_cursorClientPosition);
}

Vec2 InputSystem::GetCursorNormalizedPosition() const
{
	return Vec2();
}

