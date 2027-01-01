#pragma once
// The Vulkan recorder as a device context for the shared functions of the engine (leq_vk_context_win.cpp)
struct ID3D11DeviceContext;
namespace NLeqVk {
ID3D11DeviceContext *Context();
}
