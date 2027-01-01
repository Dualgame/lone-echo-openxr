// No system calls and no memory of its own, so that it compiles and runs on any machine.
#pragma once
#include <algorithm>
#include <atomic>
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace NLeq {
enum ESpike { kSpikeMicro, kSpikeOne, kSpikeSeveral, kSpikeClasses, kNewPace = kSpikeClasses };  // by the display intervals it cost; kNewPace: no spike, the scene got slower
struct SSpike {
    ESpike type;
    uint32_t number, frames;       // the longest frame of the row, and the length of the row
    float ms, usual, worst, extra;  // the longest frame, the median before it, their difference; the extra time of the whole row
    int lost;                      // display intervals without a new picture, more than the usual pace takes
    float load;                    // ms of level loading in the row, < 0: no level loads
    uint32_t scripts, usualscripts;
};

class CSpikeWatch {
public:
    static constexpr int kHistory = 31, kEnough = 8, kLongRow = 12;
    static constexpr float kFloor = 3;
    // A finished frame: its length, the display intervals and the pictures shown until now, the display interval in ms, ms of level loading (< 0: none), script calls.
    // True: out is a spike that ended with the frame before.
    bool Frame(uint32_t number, float ms, uint32_t intervals, uint32_t pictures, float period, float load, uint32_t scripts, SSpike &out) {
        const uint32_t shown = lastshown, drawn = lastdrawn;
        lastshown = intervals, lastdrawn = pictures;
        if (n < kEnough) {
            Add(ms, scripts);
            return false;
        }
        const float usual = sorted[n / 2], limit = std::max(kFloor, 4.45f * (usual - sorted[n / 4]));  // three times the scatter of the lower half
        const int now = ms - before > kFloor ? 1 : before - ms > kFloor ? -1 : 0;
        const float step = fabsf(ms - before);
        swing = now ? now == -turn ? swing + 1 : 1 : 0;
        turn = now;
        before = ms;
        bool islong = ms - usual > limit;
        if (swing >= 6 && ms - usual < 2 * step) {  // longer and shorter in turn: judder, no spike
            ++swingframes;
            islong = false;
        }
        if (islong && !open && period > 0) {  // others of the last frames took the same number of whole intervals: the beat with the display
            const float whole = roundf(ms / period) * period;
            int same = 0;
            for (int i = 0; i < n; ++i)
                same += fabsf(history[i] - whole) < 0.7f;
            if (whole > 1.5f * period && fabsf(ms - whole) < 0.7f && same >= 4) {
                ++beatframes;
                islong = false;
            }
        }
        const uint32_t usualscripts = scriptmean;
        Add(ms, scripts);
        if (islong) {
            if (!open) {
                open = true;
                spike = SSpike();
                spike.load = -1;
                openshown = shown, opendrawn = drawn;
            }
            ++spike.frames;
            spike.extra += ms - usual;
            if (load >= 0)
                spike.load = std::max(spike.load, 0.f) + load;
            if (ms - usual > spike.worst)
                spike.number = number, spike.ms = ms, spike.usual = usual, spike.worst = ms - usual, spike.scripts = scripts, spike.usualscripts = usualscripts;
            if (spike.frames < kLongRow)
                return false;
            Restart(kLongRow);  // no spike but a slower scene: from here on this is usual
            spike.type = kNewPace;
            open = false;
            out = spike;
            return true;
        }
        if (!open)
            return false;
        open = false;
        const float pace = period > 0 ? std::max(1.f, spike.usual / period) : 1;
        spike.lost = std::max(0, (int)(intervals - openshown) - (int)ceilf((pictures - opendrawn) * (pace > 1.1f ? pace : 1) - 0.1f));
        spike.type = spike.lost > 1 ? kSpikeSeveral : spike.lost ? kSpikeOne : kSpikeMicro;
        out = spike;
        return true;
    }
    float Usual() const { return n ? sorted[n / 2] : 0; }
    uint32_t swingframes = 0, beatframes = 0;

private:
    void Add(float ms, uint32_t scripts) {
        if (n == kHistory) {
            float *old = std::lower_bound(sorted, sorted + n, history[at]);
            memmove(old, old + 1, (sorted + n - old - 1) * sizeof(float));
            --n;
        }
        float *place = std::upper_bound(sorted, sorted + n, ms);
        memmove(place + 1, place, (sorted + n - place) * sizeof(float));
        *place = ms;
        ++n;
        history[at] = ms;
        at = (at + 1) % kHistory;
        scriptmean += ((float)scripts - scriptmean) / 16;
        if (n == 1)
            scriptmean = (float)scripts, before = ms;
    }
    void Restart(int keep) {  // the last frames become the whole history
        float last[kHistory];
        for (int i = 0; i < keep; ++i)
            last[i] = history[(at + kHistory - keep + i) % kHistory];
        n = keep, at = keep % kHistory;
        memcpy(history, last, keep * sizeof(float));
        memcpy(sorted, last, keep * sizeof(float));
        std::sort(sorted, sorted + n);
    }
    float history[kHistory] = {}, sorted[kHistory] = {}, before = 0, scriptmean = 0;  // the frames in order (a ring while it is full), and by length
    int n = 0, at = 0, turn = 0, swing = 0;
    bool open = false;
    SSpike spike = {};
    uint32_t lastshown = 0, lastdrawn = 0, openshown = 0, opendrawn = 0;
};

// Copies the newest events of a ring that its thread goes on writing: out has room for size events; returns the first valid one in out, count is their end.
// size is a power of two. Only the events after tail count.
template <class E> uint32_t CopyRing(const E *ring, uint32_t size, const std::atomic<uint32_t> &head, uint32_t tail, E *out, uint32_t &count) {
    const uint32_t end = head.load(std::memory_order_acquire);
    count = std::min(end - tail, size);
    const uint32_t from = end - count, at = from & (size - 1), first = std::min(count, size - at);
    memcpy(out, ring + at, first * sizeof(E));
    memcpy(out + first, ring, (count - first) * sizeof(E));
    std::atomic_thread_fence(std::memory_order_acquire);
    // Overwritten meanwhile; 64 more, as the thread may write events that its head does not show yet
    const int64_t gone = (int64_t)(uint32_t)(head.load(std::memory_order_acquire) - from) + 64 - size;
    return (uint32_t)std::min<int64_t>(count, std::max<int64_t>(0, gone));
}
}  // namespace NLeq
