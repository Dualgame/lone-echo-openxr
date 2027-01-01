#pragma once
// With LEQ_VK this file stands in front of the header of the same name. The enums and structs stay; the device context is the recorder of the native renderer, with the names
// that the engine calls and no D3D11 behind them. So some 150 small functions of the engine (cgrawinterface_win7.cpp ...) stay as they are
#define ID3D11DeviceContext LeqUnusedDeviceContext
#include_next <d3d11.h>
#undef ID3D11DeviceContext
#include "../leq_vk_recorder.h"
struct ID3D11DeviceContext : NLeqVk::CRecorder {};
