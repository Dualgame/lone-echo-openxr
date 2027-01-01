// Profiler: records zones (CPU and GPU), counters and frames of a session to a file.
// Off, a zone costs the load of one global and a branch. On, begin and end write 16 bytes each to a ring of the thread.
#pragma once
#include <stdint.h>
#ifdef _MSC_VER
#include "leq_msvc.h"
#endif
struct ID3D11DeviceContext;
struct ID3D11Device;
namespace NLeq {
extern unsigned gProf;  // 0: off, else the number of the recording
inline unsigned Prof() { return __builtin_expect(__atomic_load_n(&gProf, __ATOMIC_RELAXED), 0); }
unsigned ProfName(const char *text);  // a number for a name; the text is copied
unsigned ProfFunction(const void *function);  // the same for a function of this library: Class::Method

unsigned ProfBegin(unsigned name, unsigned arg = 0);  // returns what ProfEnd wants; 0: not recorded
void ProfEnd(unsigned run, unsigned arg = 0);
void ProfCount(unsigned name, double value);  // a counter: the value from now on
void ProfMark(const char *text);              // a point in time
void ProfFiber(const void *fiber);            // the thread continues on this fiber (0: its own stack); zones stay with their fiber

struct SProfName {
    const char *text;
    unsigned id;
    unsigned Id() {
        if (const unsigned cached = __atomic_load_n(&id, __ATOMIC_ACQUIRE))
            return cached;
        const unsigned value = ProfName(text);
        __atomic_store_n(&id, value, __ATOMIC_RELEASE);
        return value;
    }
};
struct SProfId { unsigned id; };
class CProfZone {
public:
    explicit CProfZone(SProfId name) : arg(0), run(name.id ? ProfBegin(name.id) : 0) {}
    explicit CProfZone(SProfName &name) : arg(0), run(Prof() ? ProfBegin(name.Id()) : 0) {}
    explicit CProfZone(const char *name) : arg(0), run(Prof() ? ProfBegin(ProfName(name)) : 0) {}  // for names that are not constant
    ~CProfZone() {
        if (run)
            ProfEnd(run, arg);
    }
    bool On() const { return run != 0; }
    unsigned arg;  // a number the zone reports at its end (instructions, bytes ...)

private:
    CProfZone(const CProfZone &);
    unsigned run;
};
#define LEQ_PROF_CAT2(a, b) a##b
#define LEQ_PROF_CAT(a, b) LEQ_PROF_CAT2(a, b)
// From here to the end of the block. A name that starts with "wait" counts as waiting, not as work.
#define LEQ_ZONE(text)                                                       \
    static ::NLeq::SProfName LEQ_PROF_CAT(leqname_, __LINE__) = {text, 0}; \
    ::NLeq::CProfZone LEQ_PROF_CAT(leqzone_, __LINE__)(LEQ_PROF_CAT(leqname_, __LINE__))
#define LEQ_ZONE_NAMED(name) ::NLeq::CProfZone LEQ_PROF_CAT(leqzone_, __LINE__)(name)

// For a function pointer; pname, when there is one, is taken instead
#define LEQ_ZONE_FUNCTION(pname, function) \
    ::NLeq::CProfZone LEQ_PROF_CAT(leqzone_, __LINE__)(::NLeq::SProfId{::NLeq::Prof() ? (pname) ? ::NLeq::ProfName(pname) : ::NLeq::ProfFunction((const void *)(function)) : 0})

// CPU and GPU zone at once; nested, begin and end on one thread
void ProfGpuBegin(ID3D11DeviceContext *, const char *name);
void ProfGpuEnd(ID3D11DeviceContext *);

// Work of the frame, added up by the thread that calls and reported once a frame
enum EProfSum { kProfDraws, kProfDispatches, kProfScripts, kProfScriptInsns, kProfSums };
extern uint64_t gProfSum[kProfSums];
inline void ProfAdd(EProfSum s, uint64_t n = 1) {
    if (Prof())
        __atomic_fetch_add(&gProfSum[s], n, __ATOMIC_RELAXED);
}

// Level loading on the game thread, for the line about a spike in leq.log: from here to the end of the block
class CProfLoad {
public:
    CProfLoad();
    ~CProfLoad();

private:
    CProfLoad(const CProfLoad &);
    uint64_t begin;
};

void SpikeSkip();     // the next three frames are no spikes: a picture of the test commands is written
bool ProfRecords();  // a recording runs; Prof() is also true for the black box of the spikes, which must stay cheap

// Frame structure, called from the game loop, leq_ovr.cpp and leq_main.cpp
void ProfInit();                                       // reads the properties debug.leq.prof (LEQ_PROF): seconds to record from here, and debug.leq.spikes (LEQ_SPIKES)
void ProfFrame();                                      // top of the game loop: recordings start and stop here
void ProfDevice(ID3D11Device *);                       // the GPU part needs the device
void ProfGpuFrame(ID3D11DeviceContext *);              // after the last GPU work of a frame
void ProfDisplay(int64_t displaytime, int64_t period);  // the runtime's plan for the frame that begins, ns
}
