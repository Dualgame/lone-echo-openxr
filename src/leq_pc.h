#pragma once
// `long` of the original source: 32 bits on Windows, 64 on arm64 Android, where the port needs int. Win32, Wwise and the mangled names of the shipped exe need long here
#define RAD_LONG long
#define LEQ_BOTH 1  // both renderers are in this exe, D3D11 and native Vulkan (src/engine/libs/gs/leq_backend.h)
#ifdef __cplusplus
// On Android a class of 8 bytes (port/include/leq_method.h); MSVC has pointers to members in that size anyway
template <class M, int SIZE = 8> using TMethod = M;
#endif
