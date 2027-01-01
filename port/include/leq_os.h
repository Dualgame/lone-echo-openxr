// The few things that Android and Windows do differently, for the files of port/ that both have.
#pragma once
#include <stdint.h>
namespace NLeq {
const int kPropertySize = 92;                     // PROP_VALUE_MAX
int Property(const char *name, char *value);      // length, 0: not set. Android: the system property, "debug.leq.eye". Windows: the environment variable LEQ_EYE
int64_t MonotonicNow();                           // ns; Android: CLOCK_MONOTONIC. Windows: the performance counter
int ThreadId();
void SleepMicroseconds(unsigned us);
}
