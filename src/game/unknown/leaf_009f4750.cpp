/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_block.h"

/* derived names: an event flag and whether a wait clears it (the wait mode
 * 0x21, AND with the pattern cleared, else 0x1, AND alone) */
struct Event009f4750 { /* derived name */

    void wait() /* derived name */
    {
        sceKernelWaitEventFlag(flag, 1, clear ? 0x21 : 0x1, 0, 0);
    }

    SceKernelEventFlag flag; /* +0x0 */
    int clear;               /* +0x8 */
};

/* derived names: a request another thread hands to this one (FUN_010c79e0
 * and FUN_012d3850 fill it and set the event flag): its record (a pointer at
 * +0x0, ints at +0x8 and +0xc) and the function to run on it */
struct Request009f4750 { /* derived name */
    void *unknown0;
    int unknown8;
    int unknownc;
};

extern bool D_5823546;                            /* derived name: the thread is to end */
extern Event009f4750 D_5823548;                   /* derived name: a request is posted */
extern Event009f4750 D_5823558;                   /* derived name: the poster has seen it run */
extern SceKernelSema D_5823568;                   /* derived name: the request is done */
extern void (*D_58235b0)(Request009f4750 *, int); /* derived name: the request's function */
extern Request009f4750 D_58235c0;                 /* derived name: the request's record */

/* derived name: the body of the thread that runs posted requests on the
 * table's first heap: each request's function run on its record, then the
 * second flag waited for and the semaphore signalled, until the end flag is
 * set (cleared again on the way out) */
// NONMATCHING: 53/71, 305 bytes against 317: only the end flag's reads: the base reads it as
// GlobalOpt's shrunk boolean (`mov al, [D_5823546]; and al, 1` and `movzx; and eax, 1; cmp eax,
// 1`), which needs the flag internal to the module with its writers (FUN_010c79e0's file) written;
// against the stand-in it is `cmp byte [D_5823546], 0`. The rest is the base's.
void FUN_009f4750() /* derived name */
{
    ThreadHeapScope05943280 heap(D_5943280[0].get());
    D_5823548.wait();
    while (!D_5823546) {
        D_58235b0(&D_58235c0, 1);
        D_5823558.wait();
        sceKernelSignalSema(D_5823568, 1);
        D_5823548.wait();
    }
    D_5823546 = false;
}
