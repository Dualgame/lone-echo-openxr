#include "leq_os.h"
#include <string.h>
#ifdef _WIN32
#include <windows.h>
int NLeq::Property(const char *name, char *value) {
    char v[64] = "LEQ_";
    const char *from = strncmp(name, "debug.leq.", 10) ? name : name + 10;
    for (size_t i = 0; from[i] && i < 50; ++i) v[4 + i] = from[i] == '.' ? '_' : (char)(from[i] >= 'a' && from[i] <= 'z' ? from[i] - 32 : from[i]), v[5 + i] = 0;
    const DWORD n = GetEnvironmentVariableA(v, value, kPropertySize);
    return n && n < (DWORD)kPropertySize ? (int)n : (value[0] = 0);
}
int64_t NLeq::MonotonicNow() {
    LARGE_INTEGER f, t;
    QueryPerformanceFrequency(&f), QueryPerformanceCounter(&t);
    return t.QuadPart / f.QuadPart * 1000000000 + t.QuadPart % f.QuadPart * 1000000000 / f.QuadPart;
}
int NLeq::ThreadId() { return (int)GetCurrentThreadId(); }
void NLeq::SleepMicroseconds(unsigned us) { Sleep((us + 999) / 1000); }
#else
#include <sys/system_properties.h>
#include <time.h>
#include <unistd.h>
static_assert(NLeq::kPropertySize == PROP_VALUE_MAX, "size of a property");
int NLeq::Property(const char *name, char *value) { return __system_property_get(name, value); }
int64_t NLeq::MonotonicNow() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000000ll + ts.tv_nsec;
}
int NLeq::ThreadId() { return gettid(); }
void NLeq::SleepMicroseconds(unsigned us) { usleep(us); }
#endif
