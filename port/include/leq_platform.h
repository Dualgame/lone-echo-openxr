// What the Android entry point gives the platform files.
#pragma once
#include <stddef.h>
struct android_app;
#ifdef _MSC_VER
#include "leq_msvc.h"
#define LEQ_PRINTF
#else
#define LEQ_PRINTF __attribute__((format(printf, 1, 2)))
#endif
namespace NLeq {
const char *DataRoot();          // folder that holds _data; '/' separators, no slash at the end
extern volatile int gLevelsLoading;  // changed by the game thread only (loads run in its fibers)
void BoostWhileLoading(bool loading);  // asks the headset for a faster CPU
unsigned int GameCoreCount();    // what the engine takes for the number of cores
android_app *App();
unsigned int PumpEvents();       // 0 when the activity ends
void Log(const char *format, ...) LEQ_PRINTF;  // logcat (tag LoneEcho) and <data root>/leq.log
void ZeroPages(void *memory, size_t size);  // memory of a heap (private and anonymous) becomes 0; whole pages go back to the kernel and come back, as zeros, when something touches them
extern bool gTestSaves;           // property debug.leq.saves "test": own folder for the saved games of a test. The game reads all slots after each save
extern int gTaskSleep;            // "set tasksleep 1": a task thread without work sleeps until a task is added; 0: it looks again every 50 microseconds
extern int gMipEvery;             // "set mipevery 1": the texture cache looks for the levels it needs in each frame, as on the PC
extern unsigned int gSmallMap;    // "set smallmap 0": physics maps with few tiny pieces also use the task threads, as on the PC
bool TinyTask(const char *name);
extern int gPairSpan;             // "set pairspan 4": pairs of bodies that a thread takes at a time, as on the PC
unsigned int WorkCount();
void WorkAdded();                 // after a task was put into a queue
void WaitForWork(unsigned int &tries, unsigned int seen);  // seen: WorkCount() before the look into the queues
extern int gTaskWait;             // "set taskwait 0": waiting threads spin as on the PC
void WaitABit(unsigned int &tries);  // for a loop that waits for other threads: spins at first, then sleeps a few microseconds, so that a thread without a core gets one (sched_yield instead cost 2 ms more CPU a frame)
}
