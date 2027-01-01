#include <windows.h>
#include <xinput.h>
#include "essentials/padding.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "os/csystime.h"
#include "os/csysmodule.h"
#include "numerics/cirange.h"
#include "os/input/csysgamepad.h"
#include "os/input/csysinputcallbackregistry.h"
#include "essentials/cglobal.h"
#include "os/input/csysgamepad_win.h"

namespace NRadEngine {

static DWORD (*XInputGetState)(DWORD, XINPUT_STATE *) = [](DWORD, XINPUT_STATE *) -> DWORD { return ERROR_DEVICE_NOT_CONNECTED; };
static DWORD (*XInputSetState)(DWORD, XINPUT_VIBRATION *) = [](DWORD, XINPUT_VIBRATION *) -> DWORD { return ERROR_DEVICE_NOT_CONNECTED; };
static DWORD (*XInputGetCapabilities)(DWORD, DWORD, XINPUT_CAPABILITIES *) = [](DWORD, DWORD, XINPUT_CAPABILITIES *) -> DWORD { return ERROR_DEVICE_NOT_CONNECTED; };
static SGamepadState kGamepadState[12];
static CiRange kRawAnalogRange(-32768, 32768);
static const float kDeadZoneLeft = CMath::Abs(7849.0f / 32768.0f);
static const float kDeadZoneRight = CMath::Abs(8689.0f / 32768.0f);
static const float kCircularDeadZoneLeft = CMath::Sqrt(kDeadZoneLeft * kDeadZoneLeft * 2.0f);
static const float kCircularDeadZoneRight = CMath::Sqrt(kDeadZoneRight * kDeadZoneRight * 2.0f);
static unsigned __int64 gXInputHandle;
static void (*connectioncb)(unsigned __int64, unsigned int, void *);
static void *connectioncbcontext;

void CSysGamePadWin::XInputFireEvents(XINPUT_GAMEPAD &xdata, unsigned __int64 port)
{
    SGamepadState curstate;
    XInputToGamepadState(xdata, curstate);
    SInputCallbackInfo cbinfo(eGamepad, port, 0, 0.0f, NULL);
    for (unsigned __int64 i = 0; i < 34; ++i) {
        if (CMath::FuzzyCmpNE(kGamepadState[port].inputs[i], curstate.inputs[i], 4.76837158e-07f)) {
            cbinfo.signalval = curstate.inputs[i];
            cbinfo.inputsignal = i;
            CGlobal<CSysInputCallbackRegistry, 0>::Instance()->SendCallback(cbinfo);
            kGamepadState[port].inputs[i] = curstate.inputs[i];
        }
    }
}

void CSysGamePadWin::XInputToGamepadState(XINPUT_GAMEPAD &xdata, SGamepadState &state)
{
    float xaxis;
    float ang;
    float mag;
    float yaxis;
    xaxis = yaxis = ang = mag = 0.0f;
    int rawanalogx;
    int rawanalogy;
    rawanalogx = xdata.sThumbLX;
    rawanalogy = xdata.sThumbLY;
    CSysGamepad::NormalizeAnalogInput(rawanalogx, rawanalogy, kRawAnalogRange, xaxis, yaxis, mag, ang);
    CSysGamepad::ApplyCircularDeadzone(xaxis, yaxis, kCircularDeadZoneLeft);
    state.inputs[0] = xaxis;
    state.inputs[1] = yaxis;
    state.inputs[2] = mag;
    state.inputs[3] = ang;
    state.inputs[4] = xaxis > 0.0f ? xaxis : 0.0f;
    state.inputs[5] = xaxis < 0.0f ? CMath::Abs(xaxis) : 0.0f;
    state.inputs[7] = yaxis < 0.0f ? CMath::Abs(yaxis) : 0.0f;
    state.inputs[6] = yaxis > 0.0f ? yaxis : 0.0f;
    xaxis = yaxis = ang = mag = 0.0f;
    rawanalogx = xdata.sThumbRX;
    rawanalogy = xdata.sThumbRY;
    CSysGamepad::NormalizeAnalogInput(rawanalogx, rawanalogy, kRawAnalogRange, xaxis, yaxis, mag, ang);
    CSysGamepad::ApplyCircularDeadzone(xaxis, yaxis, kCircularDeadZoneRight);
    state.inputs[8] = xaxis;
    state.inputs[9] = yaxis;
    state.inputs[10] = mag;
    state.inputs[11] = ang;
    state.inputs[12] = xaxis > 0.0f ? xaxis : 0.0f;
    state.inputs[13] = xaxis < 0.0f ? CMath::Abs(xaxis) : 0.0f;
    state.inputs[15] = yaxis < 0.0f ? CMath::Abs(yaxis) : 0.0f;
    state.inputs[14] = yaxis > 0.0f ? yaxis : 0.0f;
    if (xdata.bLeftTrigger < XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
        xdata.bLeftTrigger = 0;
    if (xdata.bRightTrigger < XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
        xdata.bRightTrigger = 0;
    state.inputs[17] = xdata.bLeftTrigger * (1.0f / 255.0f);
    state.inputs[19] = xdata.bRightTrigger * (1.0f / 255.0f);
    state.inputs[20] = (xdata.wButtons & XINPUT_GAMEPAD_DPAD_UP) ? 1.0f : 0.0f;
    state.inputs[21] = (xdata.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) ? 1.0f : 0.0f;
    state.inputs[22] = (xdata.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) ? 1.0f : 0.0f;
    state.inputs[23] = (xdata.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) ? 1.0f : 0.0f;
    state.inputs[28] = (xdata.wButtons & XINPUT_GAMEPAD_BACK) ? 1.0f : 0.0f;
    state.inputs[29] = (xdata.wButtons & XINPUT_GAMEPAD_START) ? 1.0f : 0.0f;
    state.inputs[30] = (xdata.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) ? 1.0f : 0.0f;
    state.inputs[31] = (xdata.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) ? 1.0f : 0.0f;
    state.inputs[16] = (xdata.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) ? 1.0f : 0.0f;
    state.inputs[18] = (xdata.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) ? 1.0f : 0.0f;
    state.inputs[24] = (xdata.wButtons & XINPUT_GAMEPAD_A) ? 1.0f : 0.0f;
    state.inputs[25] = (xdata.wButtons & XINPUT_GAMEPAD_B) ? 1.0f : 0.0f;
    state.inputs[26] = (xdata.wButtons & XINPUT_GAMEPAD_X) ? 1.0f : 0.0f;
    state.inputs[27] = (xdata.wButtons & XINPUT_GAMEPAD_Y) ? 1.0f : 0.0f;
}

void CSysGamePadWin::InitXInput()
{
    gXInputHandle = CSysModule::Load(CFixedStringT<512>("XInput9_1_0"), NULL, 0, 1);
    if (gXInputHandle) {
        XInputGetState = (DWORD (*)(DWORD, XINPUT_STATE *))CSysModule::FindMethod(gXInputHandle, "XInputGetState");
        XInputSetState = (DWORD (*)(DWORD, XINPUT_VIBRATION *))CSysModule::FindMethod(gXInputHandle, "XInputSetState");
        XInputGetCapabilities = (DWORD (*)(DWORD, DWORD, XINPUT_CAPABILITIES *))CSysModule::FindMethod(gXInputHandle, "XInputGetCapabilities");
    }
    for (unsigned __int64 i = 0; i < kMaxXInputPorts; ++i)
        for (unsigned __int64 j = 0; j < 34; ++j)
            kGamepadState[i].inputs[j] = 0.0f;
}

void CSysGamePadWin::ShutdownXInput()
{
    CSysModule::Unload(gXInputHandle, 0);
}

unsigned int CSysGamePadWin::PortValidXInput(unsigned __int64 index)
{
    XINPUT_STATE xistate;
    CMemory::Fill(&xistate, 0, sizeof(xistate));
    __try {
        return XInputGetState((DWORD)index, &xistate) == ERROR_SUCCESS;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

unsigned __int64 CSysGamePadWin::CountXInputGamepads()
{
    unsigned __int64 xicount = 0;
    __try {
        for (unsigned __int64 i = 0; i < kMaxXInputPorts; ++i) {
            devices[i].guid.Data1 = (unsigned RAD_LONG)i;
            XINPUT_CAPABILITIES caps;
            if (XInputGetCapabilities) {
                DWORD result = XInputGetCapabilities((DWORD)i, 0, &caps);
                if (result == ERROR_SUCCESS)
                    ++xicount;
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        xicount = 0;
    }
    return xicount;
}

EGamepadInputResult CSysGamePadWin::UpdateXInputState(unsigned __int64 portindex)
{
    SJoystickDevice &dev = devices[portindex];
    if (dev.flags.True(2)) {
        unsigned __int64 tick = CSysTime::GetInstructionCounter();
        unsigned __int64 freq = CSysTime::GetTicksPerSecond() / 60;
        if (tick - dev.rumblets >= freq) {
            dev.flags.Clear(2);
            dev.rumblets = tick;
            XINPUT_VIBRATION vibdata;
            vibdata.wLeftMotorSpeed = (WORD)(CMath::Clamp(dev.motorheavy, 0.0f, 1.0f) * 65535.0f);
            vibdata.wRightMotorSpeed = (WORD)(CMath::Clamp(dev.motorlight, 0.0f, 1.0f) * 65535.0f);
            DWORD result = XInputSetState((DWORD)portindex, &vibdata);
            if (result != ERROR_SUCCESS)
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error 0x%08X Setting XInput Vibration", result); } while (0);
        }
    }
    SGamepadState &gamepadstate = kGamepadState[portindex];
    gamepadstate.wasconnected = gamepadstate.isconnected;
    XINPUT_STATE xistate;
    CMemory::Fill(&xistate, 0, sizeof(xistate));
    unsigned int ret = XInputGetState((DWORD)portindex, &xistate);
    if (ret == ERROR_DEVICE_NOT_CONNECTED) {
        gamepadstate.isconnected = 0;
        if (gamepadstate.wasconnected && connectioncb)
            connectioncb(portindex, 0, connectioncbcontext);
        return eGamepadInputDeviceInvalid;
    }
    if (!gamepadstate.wasconnected) {
        gamepadstate.isconnected = 1;
        if (connectioncb)
            connectioncb(portindex, 1, connectioncbcontext);
    }
    if (ret != ERROR_SUCCESS)
        return eGamepadInputQueryFailed;
    XInputFireEvents(xistate.Gamepad, portindex);
    return eGamepadInputOk;
}

void CSysGamePadWin::EnableXInputMotor(unsigned __int64 portidx, float heavystrength, float lightstrength)
{
    SJoystickDevice &dev = devices[portidx];
    dev.flags.Set(2);
    dev.motorheavy = heavystrength;
    dev.motorlight = lightstrength;
}

void CSysGamePadWin::DisableXInputMotor(unsigned __int64 portidx)
{
    SJoystickDevice &dev = devices[portidx];
    dev.flags.Set(2);
    dev.motorheavy = dev.motorlight = 0.0f;
}

}
