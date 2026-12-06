/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_types.h"

/* the C library's import (config/imports.base.txt) and its time value: the
 * seconds and the microseconds, 64-bit each */
struct timeval {
    long tv_sec;
    long tv_usec;
};

extern "C" int gettimeofday(struct timeval *tp, void *tzp);

/* derived name: the time-stamp counter's ticks per millisecond, measured once */
static double D_598c4b0;

/* derived name: the time of day in microseconds */
static inline u64 microseconds()
{
    timeval time;
    gettimeofday(&time, 0);
    return time.tv_sec * 1000000 + time.tv_usec;
}

/* derived name: the counter's rate measured when it is not known yet: the
 * ticks counted over at least 10 microseconds of the time of day, a delay
 * loop of a million turns between the readings; the counter read as the
 * script VM's API timer reads it (tlg_hks.h, docs/DECISIONS.md D34) */
// NONMATCHING: 1 compile, 330/344 bytes: the delay loop is deleted here (LoopDeletion: an inner loop with no
// effects and a known count); the base keeps it as one loop with the time's re-read, its header the
// counter's (`inc ebx; cmp ebx, 1000000; jne` taken back to itself and from the time's test, ebx
// cleared before each read): one header for both back edges, no inner loop for LoopSimplify to split
// off. Also the rate's test loads the double before `vucomisd` (here folded)
void FUN_00d977e0()
{
    if (D_598c4b0 != 0.0)
        return;
    microseconds();
    const u64 start = microseconds();
    const u64 ticksStart = hksReadTimeStampCounter();
    while (microseconds() - start < 10) {
        for (int i = 0; i < 1000000; ++i) {}
    }
    const u64 ticks = hksReadTimeStampCounter() - ticksStart;
    const u64 elapsed = microseconds() - start;
    D_598c4b0 = double(ticks) / (double(elapsed) * 0.000001) * 0.001;
}
