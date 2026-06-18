#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Input/XboxButtonID.hpp"

class XboxController {
	friend class InputSystem;

	public:
		XboxController(int controllerID);
		~XboxController();
		bool IsConnected() const;
		int GetControllerID() const;
		AnalogJoystick const& GetLeftStick() const;
		AnalogJoystick const& GetRightStick() const;

		float GetLeftTrigger() const;
		float GetRightTrigger() const;
		KeyButtonState const& GetButton(XboxButtonID buttonID) const;
		bool IsButtonDown(XboxButtonID buttonID) const;
		bool WasButtonJustPressed(XboxButtonID buttonID) const;
		bool WasButtonJustReleased(XboxButtonID buttonID) const;
		void CheckConnectedState();
	private:
		void Update();
		void Reset();
		void UpdateJoystick(AnalogJoystick& out_joystick, short rawX, short rawY);
		void UpdateTrigger(float& out_TriggerValue, unsigned char rawValue);
		void UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag);
	private:
		int m_id = -1;
		bool m_isConnected = false;
		float m_leftTrigger = 0.f;
		float m_rightTrigger = 0.f;
		KeyButtonState m_buttons[(int) XboxButtonID::NUM];

		AnalogJoystick m_leftStick;
		AnalogJoystick m_rightStick;
};