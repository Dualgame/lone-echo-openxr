// The SSE intrinsics of the engine on NEON (externals/sse2neon.h, upstream v1.9.1, MIT).
#pragma once
#include "sse2neon.h"
#undef __int64  // sse2neon makes it int64_t (long); with -fms-extensions it is a keyword (long long), as in MSVC
