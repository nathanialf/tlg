/* src/include/tlg_game_holder01384780.h: two holders of a kernel handle,
 * static objects of the unit whose initializer is FUN_009f43e0 (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HOLDER01384780_H
#define TLG_GAME_HOLDER01384780_H

#include "tlg_types.h"

#include "tlg_sce_kernel.h"

/* derived name: an event flag's handle and a word made 1 (FUN_009f43e0:
 * `mov qword [0x5823548], 0; mov dword [0x5823550], 1`, the same at
 * 0x5823558); the destructor (leaf_01384780.cpp) deletes a handle that is
 * set and clears it */
struct Holder01384780 { /* derived name */

    Holder01384780() : handle(0), unknown8(1) {}

    ~Holder01384780();

    /* the flag made, unless it was (0xc35bc4 to 0xc35be5): waited on by one
     * thread at a time, in their order (0x21) */
    void create() /* derived name */
    {
        if (!handle) {
            sceKernelCreateEventFlag(&handle, "event", 0x21, 0, 0);
            unknown8 = 1;
        }
    }

    SceKernelEventFlag handle; /* +0x0 */
    int unknown8;              /* +0x8 */
};

/* derived name: a semaphore's handle (FUN_009f43e0: `mov qword
 * [0x5823568], 0`); the destructor (leaf_013847b0.cpp) deletes a handle
 * that is set and clears it */
struct Holder013847b0 { /* derived name */

    Holder013847b0() : handle(0) {}

    ~Holder013847b0();

    /* the semaphore made, unless it was (0xc35bec to 0xc35c30) */
    void create() /* derived name */
    {
        if (!handle)
            sceKernelCreateSema(&handle, "sema", 0, 0, 0x7fffffff, 0);
    }

    SceKernelSema handle; /* +0x0 */
};

#endif
