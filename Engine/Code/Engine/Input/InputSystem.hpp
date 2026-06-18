#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/EventSystem.hpp"


extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F2;
extern unsigned char const KEYCODE_F3;
extern unsigned char const KEYCODE_F4;
extern unsigned char const KEYCODE_F5;
extern unsigned char const KEYCODE_F6;
extern unsigned char const KEYCODE_F7;
extern unsigned char const KEYCODE_F8;
extern unsigned char const KEYCODE_F9;
extern unsigned char const KEYCODE_F10;
extern unsigned char const KEYCODE_F11;
extern unsigned char const KEYCODE_ESC;
extern unsigned char const KEYCODE_UPARROW;
extern unsigned char const KEYCODE_DOWNARROW;
extern unsigned char const KEYCODE_LEFTARROW;
extern unsigned char const KEYCODE_RIGHTARROW;
extern unsigned char const KEYCODE_RMB;
extern unsigned char const KEYCODE_LMB;
extern unsigned char const KEYCODE_ACCENT;
extern unsigned char const KEYCODE_BACK;
extern unsigned char const KEYCODE_ENTER;
extern unsigned char const KEYCODE_DELETE;
extern unsigned char const KEYCODE_HOME;
extern unsigned char const KEYCODE_END;
extern unsigned char const KEYCODE_INSERT;
extern unsigned char const KEYCODE_SHIFT;
extern unsigned char const KEYCODE_LEFTBRACKET;
extern unsigned char const KEYCODE_RIGHTBRACKET;

constexpr int NUM_KEYCODES = 256;
constexpr int NUM_XBOX_CONTROLLERS = 4;

enum class CursorMode
{
	POINTER,
	FPS,
	NUM
};

struct CursorState
{
	IntVec2 m_cursorClientDelta;
	IntVec2 m_cursorClientPosition;
	IntVec2 m_cursorClientPosAtLastFrame;

	CursorMode m_cursorMode = CursorMode::POINTER;
};


struct InputConfig {
	bool		m_isEnabled =  true;
};

class InputSystem
{
	public:
	InputSystem(InputConfig const& config);
	~InputSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();
	void Update();
	bool WasKeyJustPressed(unsigned char keyCode);
	bool WasKeyJustReleased(unsigned char keyCode);
	bool IsKeyDown(unsigned char keyCode);
	void HandleKeyPressed(unsigned char keyCode);
	void HandleKeyReleased(unsigned char keyCode);
	static bool KeyPressed(EventArgs& args);
	static bool KeyReleased(EventArgs& args);
	XboxController const& GetController(int controllerID);
	void SetCursorMode(CursorMode cursor);
	Vec2 GetCursorClientDelta() const;
	Vec2 GetCursorClientPos() const;
	Vec2 GetCursorNormalizedPosition() const;



	InputConfig m_config;

	protected:
	KeyButtonState m_keyStates[NUM_KEYCODES];
	XboxController m_controllers[NUM_XBOX_CONTROLLERS] = {0, 1, 2, 3};
	CursorState m_cursorState;
};


