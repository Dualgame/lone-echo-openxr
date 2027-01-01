// The engine's own profiler classes on the recorder of the port. The retail build keeps their declarations and no body; code that uses them works here.
#include "leq_port.h"
#include "engine/libs/profile/cprofiler.h"

namespace NRadEngine {
static thread_local struct {
    int depth;
    unsigned run[64];
} tSections;
static __attribute__((noinline)) void Begin(const char *name) {
    if (tSections.depth < 64)
        tSections.run[tSections.depth] = ::NLeq::Prof() ? ::NLeq::ProfBegin(::NLeq::ProfName(name)) : 0;
    ++tSections.depth;
}
static __attribute__((noinline)) void End() {
    if (tSections.depth && --tSections.depth < 64)
        ::NLeq::ProfEnd(tSections.run[tSections.depth]);
}

void CProfiler::Initialize() {}
void CProfiler::Shutdown() {}
void CProfiler::BeginFrame() { ++frame; }  // the frames of a recording come from CncaGame::RunLoop
void CProfiler::EndFrame() {}
void CProfiler::Marker(const char *, const char *name, unsigned __int64) { ::NLeq::ProfMark(name); }
void CProfiler::BeginSection(const char *, const char *name, unsigned __int64) { ++depth, Begin(name); }
void CProfiler::EndSection() { --depth, End(); }
CProfilerScope::CProfilerScope(const char *, const char *name, unsigned __int64) { Begin(name); }
CProfilerScope::~CProfilerScope() { End(); }
}  // namespace NRadEngine
