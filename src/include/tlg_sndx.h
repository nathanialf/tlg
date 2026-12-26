/* src/include/tlg_sndx.h: the sound runtime's API as its callers see it
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md).
 * The API functions with no address of their own are the library header's
 * inline functions: each is held inlined by its one caller and its trace
 * name is loaded only there (the census of the 43 traced APIs: 23 with an
 * address, 20 without, 19 of those with one call site). Every name here but
 * the traced API names is derived. */
#ifndef TLG_SNDX_H
#define TLG_SNDX_H

#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

int FUN_00f0a6f0(u32 id, const char *name, const char *text, float value); /* derived name */

static const u32 kTraceVariable = 0x400; /* derived name: the variables' trace bit */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0bc; /* derived name */

extern const char D_15c4782[]; /* "sceSndxSetGlobalVariableByIdF" */
extern const char D_15c47a0[]; /* "U F" */

/* derived name: sceSndxSetGlobalVariableByIdF's work under the API lock (-3 when the runtime is not
 * running, or stopped while it ran) */
inline int sndxSetGlobalVariableByIdFLocked(u32 id, float value) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00f0a6f0(id, nullptr, nullptr, value);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* the name it traces; no address of its own: its one caller, FUN_00ebe2a0, holds it inlined (the
 * string's only reference is at 0xebe400). The global variable of id `id` set to the number
 * `value` */
inline void sceSndxSetGlobalVariableByIdF(u32 id, float value)
{
    const int result = sndxSetGlobalVariableByIdFLocked(id, value);
    if ((D_179efa0 & kTraceVariable) || D_5a8e0bc != 0) {
        FUN_00ef9ba0(0, kTraceVariable, __builtin_return_address(1), result, D_15c4782, D_15c47a0,
                     id, value);
    }
}

int FUN_00f02670(float step); /* derived name */

static const u32 kTraceSystem = 0x200; /* derived name: the update's trace bit */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0b8; /* derived name */

extern const char D_15c444a[]; /* "sceSndxUpdate" */
extern const char D_15c4458[]; /* "F" */

/* derived name: the runtime advanced by `step` under the API lock (-3 when
 * the runtime is not running, or stopped while it ran) */
inline int sndxUpdateLocked(float step) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int result = FUN_00f02670(step);
    if (sndxLeave(current, next) != 0)
        return -3;
    return result;
}

/* the name it traces; no address of its own: its one caller, FUN_00ebdda0, holds it inlined. The
 * runtime advanced by `step` */
inline void sceSndxUpdate(float step)
{
    const int result = sndxUpdateLocked(step);
    if ((D_179efa0 & kTraceSystem) || D_5a8e0b8 != 0)
        FUN_00ef9ba0(0, kTraceSystem, __builtin_return_address(1), result, D_15c444a, D_15c4458,
                     step);
}

int _FDclass(float x);
int FUN_00ed8740(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ed52a0();                                                /* derived name */

static const int kFloatNan = 2;           /* derived name */
static const u32 kCategoryCount = 32;     /* derived name */
static const float kVolumeOne = 16384.0f; /* derived name: a volume of 1.0 as a category keeps it */

extern const char D_15c27e6[]; /* "Invalid category ID (%d)\n" */
extern const char D_15c2800[]; /* "Invalid SetCategoryVolume parameter category=%d (%f)\n" */
extern const char D_15c1c95[]; /* "sceSndxCategorySetVolume" */

/* derived name: sceSndxCategorySetVolume's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
inline int sndxCategorySetVolumeLocked(u32 category, float volume) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (category >= kCategoryCount) {
        done = FUN_00ed8740(-7, 0, 2045, D_15c27e6, category);
    } else if (_FDclass(volume) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 2048, D_15c2800, category, volume);
    } else {
        /* volatile: the slot's value as read and its new one, kept in the
         * frame as the API lock's (tlg_sndx_lock.h) */
        volatile s32 was;
        /* volatile: (see above) */
        volatile s32 now = (s32)((volume < 0.0f   ? 0.0f
                                  : volume < 1.0f ? volume
                                                  : 1.0f) *
                                 kVolumeOne);
        do
            was = D_5a8e008->categoryVolumes[category];
        while (sndxCompareAndSwap(&D_5a8e008->categoryVolumes[category], was, now) != was);
        done = 0;
        if (was != now)
            FUN_00ed52a0();
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* derived name: a category's volume read under the API lock into `volume`, 16384 as 1.0 (-3 when
 * the runtime is not running, or stopped while it ran); a bad category (line 2095) is reported.
 * The block's lock is taken and let go after the volume is read, and the category's level is read
 * twice after it, with no use of either here */
inline int sndxCategoryGetVolumeLocked(u32 category, float *volume) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (category >= kCategoryCount) {
        done = FUN_00ed8740(-7, 0, 2095, D_15c27e6, category);
    } else {
        Block05a8e008 *block = D_5a8e008;
        block->unknown1e0;
        /* volatile: the volume as read, kept in the frame across the lock as
         * the API lock's slots are (tlg_sndx_lock.h; 0xebe169, 0xebe1f2) */
        volatile float value = (float)block->categoryVolumes[category];
        sndxSpinLock(&block->lock1e4);
        *volume = value / kVolumeOne;
        block = D_5a8e008;
        sndxSpinUnlock(&block->lock1e4);
        block->categoryLevels[category];
        block->categoryLevels[category];
        done = 0;
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* derived name: no address of its own: its one caller, FUN_00ebe0a0, holds it inlined, and it
 * traces nothing. The volume of `category` (0 to 1), 0 when it could not be read */
inline float sndxCategoryGetVolume(u32 category) /* derived name */
{
    /* volatile: the answer, kept in the frame as the API lock's slots are
     * (tlg_sndx_lock.h): stored when the read succeeded and read back for
     * the return (0xebe273, 0xebe281) */
    volatile float volume = 0.0f;
    float value = 0.0f;
    if (sndxCategoryGetVolumeLocked(category, &value) >= 0)
        volume = value;
    return volume;
}

/* the name it traces; no address of its own: its one caller, FUN_00ebdeb0, holds it inlined. The
 * volume of `category` set to `volume` (0 to 1), the instances brought up to date when it changed;
 * a bad category (line 2045) or a NaN (line 2048) is reported */
inline void sceSndxCategorySetVolume(u32 category, float volume)
{
    const int result = sndxCategorySetVolumeLocked(category, volume);
    if ((D_179efa0 & kTraceVariable) || D_5a8e0bc != 0)
        FUN_00ef9ba0(0, kTraceVariable, __builtin_return_address(1), result, D_15c1c95, D_15c47a0,
                     category, volume);
}

/* derived names: request `request` of a resource played, by its place or by
 * the request's name (sceSndxInstancePlay and sceSndxInstancePlayByName by
 * the names they trace; src/game/sndx/leaf_00ed7980.cpp). The sound
 * manager's FUN_00eb6be0 calls both with the request 3 and keeps the
 * instance's handle they answer (0xeb7062, 0xeb7076, 0xeb707b) */
int FUN_00ed6a80(u32 resource, u32 request);
int FUN_00ed6c20(u32 handle, const char *name, u32 request);

/* derived name: the category flags of the instance of `handle` through `flags`
 * (sceSndxInstanceGetCategoryFlags by the name it passes on; its definition is
 * src/game/sndx/leaf_00ed7980.cpp's). FUN_00eb6be0 calls it with the entry's handle and reads
 * the word it fills (0xeb7637, 0xeb763c) */
void FUN_00ed7980(u32 handle, u32 *flags);

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp): two floats given to the
 * instance of `handle`. FUN_00eb6be0 calls it with the entry's handle in edi, a float in xmm0 and
 * a float in xmm1 at 0xeb78bd (the angle's share of a turn and 1.0) and at 0xeb917f; no answer is
 * read behind either call (0xeb78c2, 0xeb9184) */
void FUN_00ed73d0(u32 handle, float pan, float depth);

/* derived names (their definitions', src/game/sndx/leaf_00ed7980.cpp, lines 177, 215 and 253 of
 * the commit 1bd9fb82b): a float given to the instance of `handle`. FUN_00eb6be0 calls each with
 * the entry's handle in edi and a float in xmm0: FUN_00ed7280 at 0xeb99eb (the volume, 0 to 1),
 * FUN_00ed7550 at 0xeb8511 and FUN_00ed76a0 at 0xeb8535 (the listener's gamespeed_script, loaded
 * ahead of the first call at 0xeb8503 and again from the frame at 0xeb851e); no answer is read
 * behind any of the three (0xeb99f0, 0xeb8516, 0xeb853a) */
void FUN_00ed7280(u32 handle, float volume);
void FUN_00ed7550(u32 handle, float value);
void FUN_00ed76a0(u32 handle, float value);

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp): FUN_00eb6be0 calls it with
 * the entry's handle in edi, 1, 2 and 3 in esi and 0 in xmm0 (0xebae88 to 0xebaeb6) */
void FUN_00ed77f0(u32 handle, u32 send, float level);

/* sceSndxInstanceSetFilter (the name it traces; the parameters' names are derived; its
 * definition's, src/game/sndx/leaf_00ed7980.cpp): FUN_00eb6be0 holds it in line at 0xebb41b
 * to 0xebb596 with 7, 0, 0, 0.0, 0.0, the emitter's level at +0x98 times 0.01, and 0x10 */
void sceSndxInstanceSetFilter(u32 handle, u32 kind, u32 unknown2, u32 unknown3, float unknown4,
                              float unknown5, float unknown6, u32 unknown7);

/* sceSndxInstanceDoRelease (the name it traces; the parameter's name is derived; its
 * definition's, src/game/sndx/leaf_00ed7980.cpp): FUN_00eb6be0 holds it in line at 0xebb6ad
 * to 0xebb79d with the entry's handle */
void sceSndxInstanceDoRelease(u32 handle);

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp): sceSndxInstanceStart by
 * the name it traces. FUN_00eb6be0 calls it with the entry's handle in edi and reads no
 * result (0xebb685, 0xebb6a8, 0xebb80b) */
int FUN_00ed6df0(u32 handle);

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp): the instance's fade.
 * FUN_00eb6be0 calls it with the entry's handle in edi and the seconds in xmm0 (0xebb869) */
void FUN_00ed7010(u32 handle, float seconds);

/* sceSndxInstanceGetFadeInfo (the name the library's own message makes of its text; no trace;
 * its definition's, src/game/sndx/leaf_00ed7980.cpp): how far the instance's fade has come, 0
 * to 1.0. FUN_00eb6be0 holds it in line at 0xebb876 to 0xebba3f with the entry's handle */
void sceSndxInstanceGetFadeInfo(u32 handle, float *progress);

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp). FUN_00eb6be0 calls it
 * with the entry's handle and 0 (`xor esi, esi` at 0xebb600) or 1 (`mov esi, 1` at
 * 0xebb62b); no answer is read behind either call (0xebb607, 0xebb635) */
void FUN_00ed6ef0(u32 handle, bool paused);

static const u32 kTraceInstance = 0x1000; /* derived name: the instances' trace bit */

/* volatile: no code of the executable stores to it (leaf_00ed7980.cpp's) */
extern volatile s32 D_5a8e0c4; /* derived name */

/* derived name: the crossfaders an instance has (leaf_00ed7980.cpp's) */
extern u32 D_179ef94;

extern const char D_15c2ca8[]; /* the report of a crossfader past the count; its text is not read */
extern const char D_15c2cca[]; /* "SetXfaderByName" */
extern const char D_15c2cda[]; /* "sceSndxInstanceSetXfaderByName" */
extern const char D_15c2cf9[]; /* "H U H T" */

/* derived name: sceSndxInstanceSetXfaderByName's work under the API lock (-3 when the runtime is
 * not running, or stopped while it ran), read in line in FUN_00eb6be0 (0xeb70d9 to 0xeb7467):
 * a crossfader past the count is reported (line 5623, 0xeb7354); else the instance of `handle`
 * is taken under the caller's name (0xeb715b) and locked (0xeb7183 to 0xeb71f6), the crossfader
 * set by FUN_00f0d120 with the resource and the name (0xeb7229) and its bit of the mask set, or
 * cleared when that failed (0xeb7245, 0xeb7387), then the instance unlocked and let go (0xeb7399
 * to 0xeb73ff) */
inline int sndxInstanceSetXfaderByNameLocked(int handle, u32 xfader, int resource,
                                             const char *name) /* derived name */
{
    SndxInstance05a8e008 *instance;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (xfader >= D_179ef94) {
        done = FUN_00ed8740(-7, 0, 5623, D_15c2ca8, xfader);
    } else {
        done = FUN_00ed88e0(handle, true, D_15c2cca, &instance);
        if (done >= 0) {
            sndxInstanceLock(instance);
            done = FUN_00f0d120(&instance->xfaders[xfader], resource, 0, 0, name);
            if (done >= 0)
                instance->xfaderMask |= 1ULL << xfader;
            else
                instance->xfaderMask &= ~(1ULL << xfader);
            sndxInstanceUnlock(instance);
            sndxInstanceRelease(instance);
        }
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* the name it traces ("H U H T": the instance's handle, the crossfader, the resource's handle and
 * the name's text, 0xeb7485 to 0xeb74b1); no address of its own: FUN_00eb6be0 holds it in line
 * (first at 0xeb70b4 to 0xeb74b6) and reads its answer (`test r13d, r13d; js` at 0xeb74b6).
 * Crossfader `xfader` of the instance of `handle` set to the entry `name` of the resource */
inline int sceSndxInstanceSetXfaderByName(int handle, u32 xfader, int resource, const char *name)
{
    const int result = sndxInstanceSetXfaderByNameLocked(handle, xfader, resource, name);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2cda, D_15c2cf9,
                     handle, xfader, resource, name);
    return result;
}

/* derived name: a command of kind `unknown1` sent to the instance of `handle` with what it
 * carries (src/game/sndx/leaf_00ed7980.cpp declares it for its own callers) */
int FUN_00ed8e50(u32 handle, u32 unknown1, void *unknown2, bool unknown3, const char *caller);

/* derived name: an instance's callback as the runtime keeps it: its last parameter is the pointer
 * the caller gave with the handler, of no type to the runtime (traced as "P", 0xeb75bc). The
 * parameters are the game's handler's (FUN_00eb6840, leaf_00eb6840.cpp); the first's and the
 * fourth's types are INFERRED there */
typedef int (*SndxCallbackHandler)(void *, int event, int number, int, const char *marker,
                                   void *argument); /* derived name */

/* derived name: what command 0x26 of an instance carries: the handler stored at +0 and its
 * argument at +8 of the block handed to FUN_00ed8e50 (0xeb7541, 0xeb7549, `lea rdx, [rsp+0x220]`
 * at 0xeb752c) */
struct SndxCallbackCommand { /* derived name; field names derived */
    SndxCallbackHandler handler;
    void *argument;
};

static const u32 kCommandSetCallbackHandler = 0x26; /* derived name: `mov esi, 0x26` at 0xeb7534 */

extern const char D_15c2bea[]; /* "SetCallbackHandler" */
extern const char D_15c2bfd[]; /* "sceSndxInstanceSetCallbackHandler" */
extern const char D_15c2c1f[]; /* "H P P" */

/* derived name: sceSndxInstanceSetCallbackHandler's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran), read in line in FUN_00eb6be0 (0xeb74d0 to 0xeb759d):
 * the command sent under the caller's name (0xeb7551) */
inline int sndxInstanceSetCallbackHandlerLocked(int handle, SndxCallbackHandler handler,
                                                void *argument) /* derived name */
{
    SndxCallbackCommand command;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    command.handler = handler;
    command.argument = argument;
    const int done = FUN_00ed8e50(handle, kCommandSetCallbackHandler, &command, true, D_15c2bea);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* the name it traces ("H P P": the instance's handle, the handler and its argument, 0xeb75b5 to
 * 0xeb75e5); no address of its own: FUN_00eb6be0 holds it in line (0xeb74c4 to 0xeb75ea) and does
 * not read an answer (ebx is traced at 0xeb75c8 and not used after 0xeb75ea). The instance of
 * `handle` given the handler the runtime calls with `argument` */
inline void sceSndxInstanceSetCallbackHandler(int handle, SndxCallbackHandler handler,
                                              void *argument)
{
    const int result = sndxInstanceSetCallbackHandlerLocked(handle, handler, argument);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2bfd, D_15c2c1f,
                     handle, handler, argument);
}

/* derived names: a position, x, y, z and w (its y is read again behind the
 * store of another's x: 0xf0df24, 0xf0df68) */
struct Point00f0df90 { /* derived name */
    f32 v[4];
};

void FUN_00f0de80(const Point00f0df90 *listener, const Point00f0df90 *a, const Point00f0df90 *b,
                  Point00f0df90 *out); /* derived name */
void FUN_00f0df90(const Point00f0df90 *listener, const Point00f0df90 *points, u32 count,
                  Point00f0df90 *out); /* derived name */

#endif
