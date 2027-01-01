// Android twins of csysgamepad_*_win.cpp, csyskeyboard_win.cpp and csysmouse_win.cpp: no such device. The controllers of the headset are the
// motion controller (csysmotioncontroller_win_xb1.cpp -> CVR).
#include "os/input/csysgamepad.h"
#include "os/input/csyskeyboard.h"
#include "os/input/csysmouse.h"
#include "os/utilities/csysusers.h"

namespace NRadEngine {
void CSysGamepad::Initialize() {}
void CSysGamepad::Shutdown() {}
unsigned int CSysGamepad::PortValid(unsigned __int64) { return 0; }
CFlagsT<unsigned int, 1> CSysGamepad::PortsValid() { return CFlagsT<unsigned int, 1>(0); }
EGamepadType CSysGamepad::Type(unsigned __int64) { return eGamepadInvalid; }
unsigned __int64 CSysGamepad::CountGamepads() { return 0; }
EGamepadInputResult CSysGamepad::Update(unsigned __int64) { return eGamepadInputDeviceInvalid; }
void CSysGamepad::EnableMotor(unsigned __int64, float, float, float, float) {}
void CSysGamepad::DisableMotor(unsigned __int64) {}

void CSysKeyboard::Initialize() {}
void CSysKeyboard::Shutdown() {}
unsigned int CSysKeyboard::PortValid(unsigned __int64) { return 0; }
CFlagsT<unsigned int, 1> CSysKeyboard::PortsValid() { return CFlagsT<unsigned int, 1>(0); }
EKeyboardInputResult CSysKeyboard::GetState(unsigned __int64, SKeyboardState &, int *) { return eKeyboardInputInvalidParameter; }
void CSysKeyboard::SetCooperativeLevel(unsigned __int64, int *, unsigned int) {}

void CSysMouse::Initialize() {}
void CSysMouse::Shutdown() {}
unsigned int CSysMouse::PortValid(unsigned __int64) { return 0; }
CFlagsT<unsigned int, 1> CSysMouse::PortsValid() { return CFlagsT<unsigned int, 1>(0); }
EMouseInputResult CSysMouse::Update(unsigned __int64, int *) { return eMouseInputDeviceInvalid; }
void CSysMouse::SetCooperativeLevel(unsigned __int64, int *, unsigned int) {}
}  // namespace NRadEngine
