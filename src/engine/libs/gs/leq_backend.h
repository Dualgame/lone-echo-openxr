// Two renderers, D3D11 and native Vulkan. On Android the build has one of them, chosen when it is compiled. The PC exe holds both (LEQ_BOTH in
// src/leq_pc.h): there the Vulkan twin of a function has a name of its own, and the D3D11 function passes the call on when the exe runs with Vulkan.
#pragma once
#if defined(LEQ_ANDROID) || defined(__ANDROID__)  // the files of port/ do not have the first
#define LEQ_FORK(name) name
#define LEQ_TO_VK(call)
#ifdef LEQ_VK
constexpr bool LeqVulkan() { return true; }
#else
constexpr bool LeqVulkan() { return false; }
#endif
#else
#define LEQ_FORK(name) name##_Vk
#define LEQ_TO_VK(call) if (LeqVulkan()) return call
extern bool gLeqVulkan;  // cgs_win7.cpp; set once, before CGS::Initialize
namespace NLeq { bool ChooseVulkan(bool setting); }  // port/win/leq_main_win.cpp: the setting "renderer", or -vulkan / -d3d11 on the command line
inline bool LeqVulkan() { return gLeqVulkan; }
#endif
