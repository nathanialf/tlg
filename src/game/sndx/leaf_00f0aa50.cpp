/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

int FUN_00f0a6f0(u32 id, const char *name, void *unknown, float value); /* derived name */

static const u32 kTraceVariable = 0x400; /* derived name: the global variables' trace bit */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0bc; /* derived name */

extern const char D_15c47c8[]; /* "sceSndxSetGlobalVariableByNameS" */
extern const char D_15c47e8[]; /* "T T" */

/* derived name: sceSndxSetGlobalVariableByNameS's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxSetGlobalVariableByNameSLocked(const char *name,
                                                     char *value) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00f0a6f0(0, name, value, 0.0f);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxSetGlobalVariableByNameS (the name it traces): the global variable
 * `name` set to the text `value` */
void FUN_00f0aa50(const char *name, char *value) /* derived name */
{
    const int result = sndxSetGlobalVariableByNameSLocked(name, value);
    if ((D_179efa0 & kTraceVariable) || D_5a8e0bc != 0) {
        FUN_00ef9ba0(0, kTraceVariable, __builtin_return_address(1), result, D_15c47c8, D_15c47e8,
                     name, value);
    }
}

extern const char D_15c47a4[]; /* "sceSndxSetGlobalVariableByNameF" */
extern const char D_15c47c4[]; /* "T F" */

/* derived name: sceSndxSetGlobalVariableByNameF's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxSetGlobalVariableByNameFLocked(const char *name,
                                                     float value) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00f0a6f0(0, name, nullptr, value);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxSetGlobalVariableByNameF (the name it traces): the global variable
 * `name` set to the number `value` */
void FUN_00f0a950(const char *name, float value) /* derived name */
{
    const int result = sndxSetGlobalVariableByNameFLocked(name, value);
    if ((D_179efa0 & kTraceVariable) || D_5a8e0bc != 0) {
        FUN_00ef9ba0(0, kTraceVariable, __builtin_return_address(1), result, D_15c47a4, D_15c47c4,
                     name, value);
    }
}
