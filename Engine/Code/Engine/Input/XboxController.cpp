#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/MathUtils.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <Xinput.h>
#pragma comment (lib, "xinput")

XboxController::XboxController(int controllerID)
{
	XINPUT_STATE controllerState = {};
	DWORD result = XInputGetState(controllerID, &controllerState);
	if (result == ERROR_SUCCESS)
	{
		m_isConnected = true;
		m_leftStick.SetDeadzoneThresholds(.3f, .95f);
		m_rightStick.SetDeadzoneThresholds(.3f, .95f);
	}
	m_id = controllerID;
}

XboxController::~XboxController()
{
	
}

bool XboxController::IsConnected() const
{
	return m_isConnected;
}

int XboxController::GetControllerID() const
{
	return m_id;
}

AnalogJoystick const& XboxController::GetLeftStick() const
{
	return m_leftStick;
}

AnalogJoystick const& XboxController::GetRightStick() const
{
	return m_rightStick;
}

float XboxController::GetLeftTrigger() const
{
 return m_leftTrigger;
}

float XboxController::GetRightTrigger() const
{

return m_rightTrigger;
}

KeyButtonState const& XboxController::GetButton(XboxButtonID buttonID) const
{
	return m_buttons[static_cast<int>(buttonID)];
}

bool XboxController::IsButtonDown(XboxButtonID buttonID) const
{
	return m_buttons[static_cast<int>(buttonID)].m_isKeyBeingPressed;
}

bool XboxController::WasButtonJustPressed(XboxButtonID buttonID) const
{
	if (m_buttons[static_cast<int>(buttonID)].m_isKeyBeingPressed && !m_buttons[static_cast<int>(buttonID)].m_wasKeyBeingPressed)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool XboxController::WasButtonJustReleased(XboxButtonID buttonID) const
{
	if (!m_buttons[static_cast<int>(buttonID)].m_isKeyBeingPressed && m_buttons[static_cast<int>(buttonID)].m_wasKeyBeingPressed)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void XboxController::CheckConnectedState()
{
	XINPUT_STATE xboxControllerState = {};
	DWORD result = XInputGetState(m_id, &xboxControllerState);
	if (result == ERROR_SUCCESS)
	{
		m_isConnected = true;
		m_leftStick.SetDeadzoneThresholds(.3f, .95f);
		m_rightStick.SetDeadzoneThresholds(.3f, .95f);
	}
	else
	{
		Reset();
		m_rightStick.Reset();
		m_leftStick.Reset();
		m_isConnected = false;
	}
}

void XboxController::Update()
{
	XINPUT_STATE xboxControllerState = {};
	DWORD result = XInputGetState(m_id, &xboxControllerState);
		if (result == ERROR_SUCCESS)
		{
			UpdateButton(XboxButtonID::A, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_A);
			UpdateButton(XboxButtonID::B, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_B);
			UpdateButton(XboxButtonID::X, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_X);
			UpdateButton(XboxButtonID::Y, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_Y);
			UpdateButton(XboxButtonID::START, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_START);
			UpdateButton(XboxButtonID::SELECT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_BACK);
			UpdateButton(XboxButtonID::LEFT_BUMPER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_SHOULDER);
			UpdateButton(XboxButtonID::RIGHT_BUMPER, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_SHOULDER);
			UpdateButton(XboxButtonID::DPAD_UP, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_UP);
			UpdateButton(XboxButtonID::DPAD_DOWN, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_DOWN);
			UpdateButton(XboxButtonID::DPAD_LEFT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_LEFT);
			UpdateButton(XboxButtonID::DPAD_RIGHT, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_DPAD_RIGHT);
			UpdateButton(XboxButtonID::LEFT_STICK_DOWN, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_LEFT_THUMB);
			UpdateButton(XboxButtonID::RIGHT_STICK_DOWN, xboxControllerState.Gamepad.wButtons, XINPUT_GAMEPAD_RIGHT_THUMB);
			UpdateTrigger(m_leftTrigger, xboxControllerState.Gamepad.bLeftTrigger);
			UpdateTrigger(m_rightTrigger, xboxControllerState.Gamepad.bRightTrigger);
			UpdateJoystick(m_leftStick, xboxControllerState.Gamepad.sThumbLX, xboxControllerState.Gamepad.sThumbLY);
			UpdateJoystick(m_rightStick, xboxControllerState.Gamepad.sThumbRX, xboxControllerState.Gamepad.sThumbRY);
		}
		
	

}

void XboxController::Reset()
{
	for (int buttonIndex = 0; buttonIndex < static_cast<int>(XboxButtonID::NUM); buttonIndex++)
	{
		m_buttons[buttonIndex].m_isKeyBeingPressed = false;
		m_buttons[buttonIndex].m_wasKeyBeingPressed = false;
	}
	m_leftTrigger = 0;
	m_rightTrigger = 0;
}

void XboxController::UpdateJoystick(AnalogJoystick& out_joystick, short rawX, short rawY)
{
	float fRawX = static_cast<float>(rawX);
	float fRawY = static_cast<float>(rawY);
	fRawX = RangeMap(fRawX, -32768, 32768, -1.f, 1.f);
	fRawY = RangeMap(fRawY, -32768, 32768, -1.f, 1.f);
	Vec2 rawPos = Vec2(fRawX, fRawY);
	
	
	out_joystick.UpdatePosition(rawPos.x, rawPos.y);
}

void XboxController::UpdateTrigger(float& out_TriggerValue, unsigned char rawValue)
{
	out_TriggerValue = static_cast<float>(rawValue);
}

void XboxController::UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag)
{
	m_buttons[(int)buttonID].m_wasKeyBeingPressed = m_buttons[(int)buttonID].m_isKeyBeingPressed;
	m_buttons[(int)buttonID].m_isKeyBeingPressed = (buttonFlags & buttonFlag) == buttonFlag;
}

