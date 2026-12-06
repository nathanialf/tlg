/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived names: functions of sndx_instance.c (its name at 0x15c2def, the
 * file FUN_00ed8740's reports name), the sound runtime's instances. */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c2def[]; /* the source file's path */
extern const char D_15c2dc6[]; /* "sceSndxInstance%s() unknown handle (%d)\n" */
extern const char D_15c2c25[]; /* "GetCategoryFlags" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

// NONMATCHING: the error report of the file, the shape of leaf_00eeac70.cpp's FUN_00eeadf0 (its
// list-ilp residual); its second parameter is not read (the callers leave rsi unset)
int FUN_00ed8740(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c2def, line, format, args);
        va_end(args);
    }
    return code;
}

// NONMATCHING: block placement: the base puts the range check's report out of line (`jb` to
// 0xed89f1, after the releases), the build falls through to it
int FUN_00ed88e0(u32 handle, bool unknown1, const char *caller, SndxInstance05a8e008 **instance)
{
    *instance = 0;
    const u32 index = handle & D_5a8e008->indexMask;
    const s32 slot = index - D_5a8e008->firstIndex;
    if (index < D_5a8e008->firstIndex || slot < 0 || index > D_5a8e008->lastIndex) {
        if (caller)
            FUN_00ed8740(-9, 0, 455, D_15c2dc6, caller, handle);
        return -9;
    }
    SndxInstance05a8e008 *found = &D_5a8e008->instances[slot];
    if (!sndxInstanceAcquire(found))
        return -9;
    if (found->handle != handle) {
        sndxInstanceRelease(found);
        return -9;
    }
    if ((found->unknownF0 & 1) &&
        (!unknown1 || (!(found->unknown138 & 0x40) && found->unknown440 == 0))) {
        *instance = found;
        return 0;
    }
    sndxInstanceRelease(found);
    return -9;
}

/* the API's GetCategoryFlags (sceSndxInstanceGetCategoryFlags by the name it
 * passes FUN_00ed88e0): the category flags of the instance of `handle`
 * through `flags` (0 first, and when there is no such instance) */
// NONMATCHING: the base reads `instance` once (rbx) for the lock, the flags and the release; the
// build reloads it after the spin lock, whose volatile store to its count of tries clobbers every
// load for GVN (MemoryDependence 3.7: a store that is not unordered); and the base keeps the
// final `result >= 0` (its spill at -0x4c) where the build folds it
void FUN_00ed7980(u32 handle, u32 *flags) /* derived name */
{
    SndxInstance05a8e008 *instance;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (flags)
        *flags = 0;
    if (sndxEnter(current, next) == 0) {
        u32 value;
        const int result = FUN_00ed88e0(handle, true, D_15c2c25, &instance);
        if (result >= 0) {
            sndxSpinLock(&instance->lock10c);
            value = instance->categoryFlags;
            sndxSpinUnlock(&instance->lock10c);
            sndxInstanceRelease(instance);
        }
        if (flags && result >= 0)
            *flags = value;
        sndxLeave(current, next);
    }
}

/* derived name: the state bits of the instance of `handle` (the word at
 * +0xf0, 0x40 when +0x454 is past +0x450, 0x8, 0x10 and 0x200 for its flags,
 * 0x40000000 for +0xfb, 0x20000000 when it is the block's instance at
 * +0x158), 0 when there is none, -3 when the runtime is not running */
// NONMATCHING: order only: the build loads D_5a8e008 first in the block that reads +0xfb and the
// handle, the base after them (105 of 108 instructions equal). Round 555C (the module's machine
// dumps): the order before allocation is the base's (+0xfb, the lea, the handle, the global) and
// every register is; the post-RA top-down list scheduler lifts the global's load (a chain of two
// loads, the greater height) to the block's top, where the base's keeps it third
int FUN_00ed8100(u32 handle) /* derived name */
{
    SndxInstance05a8e008 *instance;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int state = 0;
        if (FUN_00ed88e0(handle, true, 0, &instance) >= 0) {
            state = instance->unknownF0;
            if (instance->unknown454 > instance->unknown450)
                state |= 0x40;
            if (instance->unknownF6)
                state |= 0x8;
            if (instance->unknownF7)
                state |= 0x10;
            if (instance->unknown30 < 0)
                state |= 0x200;
            if (instance->unknownFB)
                state |= 0x40000000;
            if (instance->handle == D_5a8e008->unknown158)
                state |= 0x20000000;
            sndxInstanceRelease(instance);
        }
        if (sndxLeave(current, next) == 0)
            result = state;
    }
    return result;
}

/* Dinkumware's class of a float (NID verified as "_FDclass"): 2 for a NaN */
int _FDclass(float x);

static const int kFloatNan = 2;           /* derived name */
static const u32 kTraceInstance = 0x1000; /* derived name */

/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0c4; /* derived name */

/* derived name: what a command of an instance carries (FUN_00ed8e50's third
 * parameter), 0x48 bytes read by the command's kind */
union Argument00ed8e50 { /* derived name */
    f32 floats[18];
    s32 numbers[18];
};

int FUN_00ed8e50(u32 handle, u32 unknown1, void *unknown2, bool unknown3, const char *caller);

extern const char D_15c2895[]; /* "H F" */
extern const char D_15c2a3b[]; /* "Invalid SetVolume parameter handle=%d (%f)\n" */
extern const char D_15c2a67[]; /* "SetVolume" */
extern const char D_15c2a71[]; /* "sceSndxInstanceSetVolume" */

/* sceSndxInstanceSetVolume (the name it traces): command 11 of the instance
 * of `handle` with the volume; a NaN is reported (line 4119) */
// NONMATCHING: equal but for the trace's first two arguments. The unit alone passes the unread
// first one (`xor edi, edi`, 329 bytes for 327); in a mini with leaf_00ef9ba0.cpp it is left unset
// as in the base, and so is the mask (`mov esi, 0x1000` missing, 322 bytes): the base's trace
// reads neither but its callers pass the mask (round 922D's notes)
void FUN_00ed7280(u32 handle, float volume) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int done;
        if (_FDclass(volume) == kFloatNan) {
            done = FUN_00ed8740(-7, 0, 4119, D_15c2a3b, handle, volume);
        } else {
            argument.floats[0] = volume;
            done = FUN_00ed8e50(handle, 11, &argument, true, D_15c2a67);
        }
        if (sndxLeave(current, next) == 0)
            result = done;
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2a71, D_15c2895,
                     handle, volume);
    }
}

extern const char D_15c2ad3[]; /* "Invalid SetPitch parameter handle=%d (%f)\n" */
extern const char D_15c2afe[]; /* "SetPitch" */
extern const char D_15c2b07[]; /* "sceSndxInstanceSetPitch" */

/* sceSndxInstanceSetPitch (the name it traces): command 24 of the instance of
 * `handle` with the value; a NaN is reported (line 4646) */
// NONMATCHING: FUN_00ed7280's shape and its residual (the trace's first two arguments)
void FUN_00ed7550(u32 handle, float value) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int done;
        if (_FDclass(value) == kFloatNan) {
            done = FUN_00ed8740(-7, 0, 4646, D_15c2ad3, handle, value);
        } else {
            argument.floats[0] = value;
            done = FUN_00ed8e50(handle, 24, &argument, true, D_15c2afe);
        }
        if (sndxLeave(current, next) == 0)
            result = done;
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2b07, D_15c2895,
                     handle, value);
    }
}

extern const char D_15c2b1f[]; /* "Invalid SetSpeed parameter handle=%d (%f)\n" */
extern const char D_15c2b4a[]; /* "SetSpeed" */
extern const char D_15c2b53[]; /* "sceSndxInstanceSetSpeed" */

/* sceSndxInstanceSetSpeed (the name it traces): command 25 of the instance of
 * `handle` with the value; a NaN is reported (line 4669) */
// NONMATCHING: FUN_00ed7280's shape and its residual (the trace's first two arguments)
void FUN_00ed76a0(u32 handle, float value) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int done;
        if (_FDclass(value) == kFloatNan) {
            done = FUN_00ed8740(-7, 0, 4669, D_15c2b1f, handle, value);
        } else {
            argument.floats[0] = value;
            done = FUN_00ed8e50(handle, 25, &argument, true, D_15c2b4a);
        }
        if (sndxLeave(current, next) == 0)
            result = done;
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2b53, D_15c2895,
                     handle, value);
    }
}

extern const char D_15c2a00[]; /* "H F F" */
extern const char D_15c29b9[]; /* "Invalid DoFade parameter handle=%d (%f,%f)\n" */
extern const char D_15c29e5[]; /* "Fade" */
extern const char D_15c29ea[]; /* "sceSndxInstanceDoFade" */

/* derived name: a fade of the instance of `handle` (command 6) to `volume`
 * over `seconds`; a NaN is reported (line 3951) */
static inline int sndxInstanceFade(u32 handle, float volume, float seconds) /* derived name */
{
    if (_FDclass(volume) == kFloatNan || _FDclass(seconds) == kFloatNan)
        return FUN_00ed8740(-7, 0, 3951, D_15c29b9, handle, volume, seconds);
    Argument00ed8e50 argument;
    argument.numbers[0] = 0;
    argument.floats[1] = volume;
    argument.floats[2] = seconds;
    return FUN_00ed8e50(handle, 6, &argument, true, D_15c29e5);
}

/* sceSndxInstanceDoFade (the name it traces): the instance of `handle` faded
 * to silence over `seconds` */
// NONMATCHING: FUN_00ed7280's residual (the trace's first two arguments)
void FUN_00ed7010(u32 handle, float seconds) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        const int done = sndxInstanceFade(handle, 0.0f, seconds);
        if (sndxLeave(current, next) == 0)
            result = done;
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c29ea, D_15c2a00,
                     handle, 0.0f, seconds);
    }
}

extern const char D_15c2a8a[]; /* "Invalid SetPan parameter handle=%d (%f,%f)\n" */
extern const char D_15c2ab6[]; /* "SetPan" */
extern const char D_15c2abd[]; /* "sceSndxInstanceSetPan" */

/* sceSndxInstanceSetPan (the name it traces): command 16 of the instance of
 * `handle` with the two values; a NaN is reported (line 4530) */
// NONMATCHING: FUN_00ed7280's residual (the trace's first two arguments)
void FUN_00ed73d0(u32 handle, float pan, float depth) /* derived names */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    int result = -3;
    if (sndxEnter(current, next) == 0) {
        int done;
        if (_FDclass(pan) == kFloatNan || _FDclass(depth) == kFloatNan) {
            done = FUN_00ed8740(-7, 0, 4530, D_15c2a8a, handle, pan, depth);
        } else {
            argument.floats[0] = pan;
            argument.floats[1] = depth;
            done = FUN_00ed8e50(handle, 16, &argument, true, D_15c2ab6);
        }
        if (sndxLeave(current, next) == 0)
            result = done;
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2abd, D_15c2a00,
                     handle, pan, depth);
    }
}

/* derived names: what the commands of an automation carry: a send's levels
 * (command 28: the level of `mask`'s bit set), a pair (command 29) and a
 * value written into the instance (command 22: `size` bytes at `offset`,
 * the `index`th of them) */
struct SendArgument00edb680 { /* derived name */
    s32 index;
    f32 levels[5];
    u32 mask; /* +0x18 */
};

struct PairArgument00edb680 { /* derived name */
    s32 index;
    f32 values[2];
    u32 mask; /* +0xc */
};

struct BlockArgument00edb680 { /* derived name */
    s32 kind;
    u64 offset; /* +0x8 */
    s32 size;   /* +0x10 */
    s32 index;  /* +0x14 */
    f32 value;  /* +0x18 */
};

union Automation00edb680 { /* derived name */
    Argument00ed8e50 plain;
    SendArgument00edb680 send;
    PairArgument00edb680 pair;
    BlockArgument00edb680 block;
};

/* derived name: the command of each of the first eleven automation types */
static const u32 D_1520f80[11] = {
#include "gen/D_1520f80.inc"
};

extern const char D_15c2da8[]; /* "Invalid automation type (%d)\n" */

/* derived name: an automation's value applied to an instance: types 0 to 10
 * a command of the table with the value, 0x20 to 0x27, 0x30 to 0x37 and
 * 0x40 to 0x47 a send's level, 0x50 to 0x57 a pair's second value, 0x80 to
 * 0x8f and 0xac to 0xbb a value of one of the instance's two blocks; any
 * other type is reported (line 2201) */
int FUN_00edb680(SndxInstance05a8e008 *instance, u32 type, float value) /* derived name */
{
    Automation00edb680 argument;
    u32 command;
    argument.plain.floats[0] = value;
    const bool listed = type < 11;
    if (!listed) {
        switch (type & ~7u) {
        case 0x20:
            argument.send.index = type - 0x20;
            argument.send.levels[2] = value;
            argument.send.mask = 4;
            command = 28;
            break;
        case 0x40:
            argument.send.index = type - 0x40;
            argument.send.levels[4] = value;
            argument.send.mask = 0x10;
            command = 28;
            break;
        case 0x30:
            argument.send.index = type - 0x30;
            argument.send.levels[3] = value;
            argument.send.mask = 8;
            command = 28;
            break;
        case 0x50:
            argument.pair.index = type - 0x50;
            argument.pair.values[1] = value;
            argument.pair.mask = 2;
            command = 29;
            break;
        default:
            if ((type & ~0xfu) == 0x80) {
                argument.block.index = type - 0x80;
                argument.block.kind = 2;
                argument.block.offset = 0x488;
            } else if (type - 0xac < 0x10) {
                argument.block.index = type - 0xac;
                argument.block.kind = 4;
                argument.block.offset = 0x4a8;
            } else {
                return FUN_00ed8740(-7, 0, 2201, D_15c2da8, type);
            }
            argument.block.size = 0x10;
            argument.block.value = value;
            command = 22;
            break;
        }
    } else {
        command = D_1520f80[static_cast<int>(type)];
    }
    return FUN_00ed8e50(instance->handle, command, &argument, false, 0);
}
