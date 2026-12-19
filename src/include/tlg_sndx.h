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

#endif
