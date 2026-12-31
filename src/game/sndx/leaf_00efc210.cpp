/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived names: the API's resource calls (0x800 their trace bit) */
int FUN_00efd2a0(void *data, const char *name, u64 unknown2); /* derived name */
int FUN_00efe640(u32 id, int now);                            /* derived name */
int FUN_00eff2a0(u32 id, bool registered, const char *caller,
                 Entry05a8e0d8 **entry); /* derived name */

static const u32 kTraceResource = 0x800; /* derived name */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0c0; /* derived name */

extern const char D_15c3e11[]; /* "sceSndxResourceRegister" */
extern const char D_15c3e29[]; /* "P T U64 X" */

/* derived name: sceSndxResourceRegister's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxResourceRegisterLocked(void *data, const char *name) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00efd2a0(data, name, 0);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxResourceRegister (the name it traces): the resource at `data`
 * registered as `name`; its result */
int FUN_00efc210(void *data, const char *name) /* derived name */
{
    const int result = sndxResourceRegisterLocked(data, name);
    if ((D_179efa0 & kTraceResource) || D_5a8e0c0 != 0) {
        FUN_00ef9ba0(0, kTraceResource, __builtin_return_address(1), result, D_15c3e11, D_15c3e29,
                     data, name, (u64)0, 0);
    }
    return result;
}

extern const char D_15c3e33[]; /* "sceSndxResourceUnregister" */
extern const char D_15c4228[]; /* "H &P &S" */

/* derived name: sceSndxResourceUnregister's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxResourceUnregisterLocked(int handle) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00efe640(handle, 1);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxResourceUnregister (the name it traces): the resource of `handle`
 * let go at once; its result */
int FUN_00efc330(int handle) /* derived name */
{
    const int result = sndxResourceUnregisterLocked(handle);
    if ((D_179efa0 & kTraceResource) || D_5a8e0c0 != 0) {
        FUN_00ef9ba0(0, kTraceResource, __builtin_return_address(1), result, D_15c3e33, D_15c4228,
                     handle, (void *)0, (const char *)0);
    }
    return result;
}

extern const char D_15c3e6a[]; /* "SetUserData" */
extern const char D_15c3e76[]; /* "sceSndxResourceSetUserData" */
extern const char D_15c3e91[]; /* "H P" */

/* derived name: sceSndxResourceSetUserData's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxResourceSetUserDataLocked(u32 handle, void *userData) /* derived name */
{
    Entry05a8e0d8 *entry;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done = FUN_00eff2a0(handle, false, D_15c3e6a, &entry);
    if (done >= 0) {
        Entry05a8e0d8 *const found = entry;
        found->userData = userData;
        sndxResourceRelease(found);
        done = 0;
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxResourceSetUserData (the name it traces): `userData` kept with the
 * resource of `handle`; its result. In line in FUN_00edf320 (0xedf5b0 to 0xedf6c0) */
int sceSndxResourceSetUserData(u32 handle, void *userData)
{
    const int result = sndxResourceSetUserDataLocked(handle, userData);
    if ((D_179efa0 & kTraceResource) || D_5a8e0c0 != 0) {
        FUN_00ef9ba0(0, kTraceResource, __builtin_return_address(1), result, D_15c3e76, D_15c3e91,
                     handle, userData);
    }
    return result;
}
