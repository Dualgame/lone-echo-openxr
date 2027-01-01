// Call stacks of the game thread, taken only while a frame is already too long.
#pragma once
#include <stdint.h>

namespace NLeq {
void StacksStart();                                         // on the game thread, once; the stacks go to DataRoot()/stacks.txt
void StacksFrame(uint32_t frame, uint64_t now, float usual);  // top of the loop, on the game thread: the frame that begins, CLOCK_MONOTONIC in ns, its usual length in ms (0: do not watch)
}  // namespace NLeq
