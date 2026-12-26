/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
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

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file, the shape of leaf_00eeac70.cpp's
 * FUN_00eeadf0; its second parameter is not read (the callers leave rsi unset) */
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
        (!unknown1 || (!(found->parameters.unknown28 & 0x40) && found->unknown440 == 0))) {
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
            sndxInstanceLock(instance);
            value = instance->categoryFlags;
            sndxInstanceUnlock(instance);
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

/* The bits of an instance's state that the game's report of a refused
 * variable walks, one "%d " each (`inc rbx; cmp rbx, 0xb` at 0xeb8482 in
 * FUN_00eb6be0, at each of its nineteen loops, rolled). INFERRED: the count
 * is this library's own and is defined here, in the unit of the state's
 * getter FUN_00ed8100, external as a C file's const is; the unit that walks
 * it reads its declaration only (tlg_game_object00f0e560.h). */
/* that the count is defined in THIS unit is inferred (it stands beside the
 * state's getter, whose bits it counts); the base's print loop shows the
 * eleven and one bit of the state a turn (0xeb9f55 to 0xeb9f72), not the
 * count's place, and not that it is the element count of D_1520f80 */
extern const u64 kInstanceStateBits = 11; /* derived name */

static const int kFloatNan = 2;           /* derived name */
static const u32 kTraceInstance = 0x1000; /* derived name */

/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0c4; /* derived name */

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

/* derived name: what a command of an instance carries (FUN_00ed8e50's third
 * parameter), 0x48 bytes read by the command's kind; one union for every
 * sender: command 22 holds eight bytes at +8 (0xedb754, 0xedb773), so the
 * filter's words at +4 and +8 are no two neighbours of one array to the
 * compiler and its four zeros stay four stores (0xebb490 to 0xebb4b1) */
union Argument00ed8e50 { /* derived name */
    f32 floats[18];
    s32 numbers[18];
    bool flag; /* command 2's (a pause) */
    SendArgument00edb680 send;
    PairArgument00edb680 pair;
    BlockArgument00edb680 block;
};

int FUN_00ed8e50(u32 handle, u32 unknown1, void *unknown2, bool unknown3, const char *caller);

extern const char D_15c2895[]; /* "H F" */
extern const char D_15c2a3b[]; /* "Invalid SetVolume parameter handle=%d (%f)\n" */
extern const char D_15c2a67[]; /* "SetVolume" */
extern const char D_15c2a71[]; /* "sceSndxInstanceSetVolume" */

/* derived name: sceSndxInstanceSetVolume's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetVolumeLocked(u32 handle, float volume) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (_FDclass(volume) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 4119, D_15c2a3b, handle, volume);
    } else {
        argument.floats[0] = volume;
        done = FUN_00ed8e50(handle, 11, &argument, true, D_15c2a67);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetVolume (the name it traces): command 11 of the instance
 * of `handle` with the volume; a NaN is reported (line 4119) */
void FUN_00ed7280(u32 handle, float volume) /* derived name */
{
    const int result = sndxInstanceSetVolumeLocked(handle, volume);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2a71, D_15c2895,
                     handle, volume);
    }
}

extern const char D_15c2ad3[]; /* "Invalid SetPitch parameter handle=%d (%f)\n" */
extern const char D_15c2afe[]; /* "SetPitch" */
extern const char D_15c2b07[]; /* "sceSndxInstanceSetPitch" */

/* derived name: sceSndxInstanceSetPitch's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetPitchLocked(u32 handle, float value) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (_FDclass(value) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 4646, D_15c2ad3, handle, value);
    } else {
        argument.floats[0] = value;
        done = FUN_00ed8e50(handle, 24, &argument, true, D_15c2afe);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetPitch (the name it traces): command 24 of the instance of
 * `handle` with the value; a NaN is reported (line 4646) */
void FUN_00ed7550(u32 handle, float value) /* derived name */
{
    const int result = sndxInstanceSetPitchLocked(handle, value);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2b07, D_15c2895,
                     handle, value);
    }
}

extern const char D_15c2b6b[]; /* "SetFilter" */
extern const char D_15c2b75[]; /* "sceSndxInstanceSetFilter" */
extern const char D_15c2b8e[]; /* "H U U U F F F X" */

/* derived names: sceSndxInstanceSetFilter's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran): command 28 with seven words, as FUN_00eb6be0
 * holds it in line (the lock 0xebb41b to 0xebb467, the words stored at 0xebb485 to 0xebb4ce,
 * `mov esi, 0x1c` at 0xebb478, FUN_00ed8e50 at 0xebb4d9, the lock left 0xebb4e0 to 0xebb525).
 * No float is tested for a NaN there */
static inline int sndxInstanceSetFilterLocked(u32 handle, u32 kind, u32 unknown2, u32 unknown3,
                                              float unknown4, float unknown5, float unknown6,
                                              u32 unknown7) /* derived names */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    argument.numbers[0] = kind;
    argument.numbers[1] = unknown2;
    argument.numbers[2] = unknown3;
    argument.floats[3] = unknown4;
    argument.floats[4] = unknown5;
    argument.floats[5] = unknown6;
    argument.numbers[6] = unknown7;
    const int done = FUN_00ed8e50(handle, 28, &argument, true, D_15c2b6b);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetFilter (the name it traces: a fact; the parameters' names are derived):
 * the executable holds no copy of it out of line: its three texts are referenced by
 * FUN_00eb6be0 alone (0xebb469, 0xebb54a, 0xebb551), where it stands in line. Its
 * parameters are read from the trace's format, "H U U U F F F X": the handle, three
 * unsigned words, three floats and a word printed in hexadecimal */
void sceSndxInstanceSetFilter(u32 handle, u32 kind, u32 unknown2, u32 unknown3, float unknown4,
                              float unknown5, float unknown6, u32 unknown7)
{
    const int result = sndxInstanceSetFilterLocked(handle, kind, unknown2, unknown3, unknown4,
                                                   unknown5, unknown6, unknown7);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2b75, D_15c2b8e,
                     handle, kind, unknown2, unknown3, unknown4, unknown5, unknown6, unknown7);
    }
}

extern const char D_15c2b1f[]; /* "Invalid SetSpeed parameter handle=%d (%f)\n" */
extern const char D_15c2b4a[]; /* "SetSpeed" */
extern const char D_15c2b53[]; /* "sceSndxInstanceSetSpeed" */

/* derived name: sceSndxInstanceSetSpeed's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetSpeedLocked(u32 handle, float value) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (_FDclass(value) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 4669, D_15c2b1f, handle, value);
    } else {
        argument.floats[0] = value;
        done = FUN_00ed8e50(handle, 25, &argument, true, D_15c2b4a);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetSpeed (the name it traces): command 25 of the instance of
 * `handle` with the value; a NaN is reported (line 4669) */
void FUN_00ed76a0(u32 handle, float value) /* derived name */
{
    const int result = sndxInstanceSetSpeedLocked(handle, value);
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

/* derived name: sceSndxInstanceDoFade's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceDoFadeLocked(u32 handle, float seconds) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = sndxInstanceFade(handle, 0.0f, seconds);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceDoFade (the name it traces): the instance of `handle` faded
 * to silence over `seconds` */
void FUN_00ed7010(u32 handle, float seconds) /* derived name */
{
    const int result = sndxInstanceDoFadeLocked(handle, seconds);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c29ea, D_15c2a00,
                     handle, 0.0f, seconds);
    }
}

extern const char D_15c2a8a[]; /* "Invalid SetPan parameter handle=%d (%f,%f)\n" */
extern const char D_15c2ab6[]; /* "SetPan" */
extern const char D_15c2abd[]; /* "sceSndxInstanceSetPan" */

/* derived name: sceSndxInstanceSetPan's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetPanLocked(u32 handle, float pan, float depth) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (_FDclass(pan) == kFloatNan || _FDclass(depth) == kFloatNan) {
        done = FUN_00ed8740(-7, 0, 4530, D_15c2a8a, handle, pan, depth);
    } else {
        argument.floats[0] = pan;
        argument.floats[1] = depth;
        done = FUN_00ed8e50(handle, 16, &argument, true, D_15c2ab6);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetPan (the name it traces): command 16 of the instance of
 * `handle` with the two values; a NaN is reported (line 4530) */
void FUN_00ed73d0(u32 handle, float pan, float depth) /* derived names */
{
    const int result = sndxInstanceSetPanLocked(handle, pan, depth);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2abd, D_15c2a00,
                     handle, pan, depth);
    }
}

extern const char D_15c2b9e[]; /* "Invalid send parameter (%d,%d,%f)\n" */
extern const char D_15c2bc1[]; /* "SetSend" */
extern const char D_15c2bc9[]; /* "sceSndxInstanceSetSend" */
extern const char D_15c2be0[]; /* "H U I F X" */

/* derived name: sceSndxInstanceSetSend's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetSendLocked(u32 handle, u32 send, float level) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done;
    if (send >= 8) {
        done = FUN_00ed8740(-7, 0, 4775, D_15c2b9e, send, -1, level);
    } else {
        argument.numbers[0] = send;
        argument.numbers[1] = -1;
        argument.floats[2] = level;
        argument.numbers[3] = 2;
        done = FUN_00ed8e50(handle, 29, &argument, true, D_15c2bc1);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetSend (the name it traces): command 29 of the instance of
 * `handle` with the level of send `send` (below 8; another is reported, line
 * 4775); the -1 and the 2 it passes and traces are constants here */
void FUN_00ed77f0(u32 handle, u32 send, float level) /* derived names */
{
    const int result = sndxInstanceSetSendLocked(handle, send, level);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2bc9, D_15c2be0,
                     handle, send, -1, level, 2);
    }
}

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
    Argument00ed8e50 argument;
    u32 command;
    argument.floats[0] = value;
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

extern const char D_15c287c[]; /* "Stop" */
extern const char D_15c2881[]; /* "sceSndxInstanceStop" */

/* derived name: a stop of the instance of `handle` (command 1) after
 * `seconds` */
static inline int sndxInstanceStop(int handle, float seconds) /* derived name */
{
    Argument00ed8e50 argument;
    argument.floats[0] = seconds;
    return FUN_00ed8e50(handle, 1, &argument, false, D_15c287c);
}

/* derived name: sceSndxInstanceStop's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceStopLocked(int handle) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = sndxInstanceStop(handle, 0.0f);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceStop (the name it traces): the instance of `handle` stopped
 * at once */
void FUN_00ed5e10(int handle) /* derived name */
{
    const int result = sndxInstanceStopLocked(handle);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2881, D_15c2895,
                     handle, 0.0f);
    }
}

extern const char D_15c2935[]; /* "Start" */
extern const char D_15c293b[]; /* "sceSndxInstanceStart" */
extern const char D_15c2950[]; /* "H" */

/* derived name: sceSndxInstanceStart's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceStartLocked(u32 handle) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00ed8e50(handle, 0, 0, false, D_15c2935);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceStart (the name it traces): command 0 of the instance of
 * `handle`; its result, -3 when the runtime is not running */
int FUN_00ed6df0(u32 handle) /* derived name */
{
    const int result = sndxInstanceStartLocked(handle);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c293b, D_15c2950,
                     handle);
    return result;
}

extern const char D_15c2977[]; /* "Pause" */
extern const char D_15c297d[]; /* "sceSndxInstancePause" */
extern const char D_15c2992[]; /* "P B" */

/* derived name: sceSndxInstancePause's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstancePauseLocked(u32 handle, bool paused) /* derived name */
{
    Argument00ed8e50 argument;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    argument.flag = paused;
    const int done = FUN_00ed8e50(handle, 2, &argument, true, D_15c2977);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstancePause (the name it traces): command 2 of the instance of
 * `handle`, paused or resumed */
void FUN_00ed6ef0(u32 handle, bool paused) /* derived name */
{
    const int result = sndxInstancePauseLocked(handle, paused);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c297d, D_15c2992,
                     handle, paused);
    }
}

extern const char D_15c2996[]; /* "DoRelease" */
extern const char D_15c29a0[]; /* "sceSndxInstanceDoRelease" */

/* derived name: sceSndxInstanceDoRelease's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran): command 3 with no argument, as FUN_00eb6be0
 * holds it in line (the lock 0xebb6b1 to 0xebb6fd, `mov esi, 3`, `xor edx, edx` and `mov
 * ecx, 1` at 0xebb706 to 0xebb70d, FUN_00ed8e50 at 0xebb715, the lock left 0xebb71c to
 * 0xebb75f) */
static inline int sndxInstanceDoReleaseLocked(u32 handle) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00ed8e50(handle, 3, 0, true, D_15c2996);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceDoRelease (the name it traces: a fact; the parameter's name is derived):
 * the executable holds no copy of it out of line: its two texts are referenced by
 * FUN_00eb6be0 alone (0xebb6ff, 0xebb779), where it stands in line. Its format is "H",
 * the one of sceSndxInstanceStart (FUN_00ed6df0, 0xed6eac) and of
 * sceSndxInstanceCancelKeep (FUN_00ed7180, 0xed723c): the handle alone */
void sceSndxInstanceDoRelease(u32 handle)
{
    const int result = sndxInstanceDoReleaseLocked(handle);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c29a0, D_15c2950,
                     handle);
}

extern const char D_15c2a06[]; /* "GetFadeInfo" */

/* sceSndxInstanceGetFadeInfo: the name is the one the library's own message makes of the
 * text it passes FUN_00ed88e0 ("sceSndxInstance%s() unknown handle (%d)" at 0x15c2dc6 with
 * "GetFadeInfo" at 0x15c2a06): a name from a message. It has no trace; the parameters'
 * names are derived. The fade goes out through the caller's pointer, as FUN_00ed7980's
 * flags do. The executable holds no copy of it out of line: its text
 * has ONE reference, FUN_00eb6be0's (0xebb8c7), where it stands in line: 0 first (0xebb87a,
 * and again behind the look-up, 0xebb8e6); under the API lock (0xebb87e to 0xebb8c5) and the
 * instance's own (0xebb8fa to 0xebb969) the instance's +0x450 over its +0x454, or 1.0 where
 * the first is not below the second (0xebb96b to 0xebb989); the instance unlocked and
 * released (0xebb991 to 0xebb9f8), the API lock left with its result unread (0xebb9fa to
 * 0xebba3d). The shape is FUN_00ed7980's and FUN_00ed8100's */
void sceSndxInstanceGetFadeInfo(u32 handle, float *progress)
{
    SndxInstance05a8e008 *instance;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    *progress = 0.0f;
    if (sndxEnter(current, next) == 0) {
        if (FUN_00ed88e0(handle, true, D_15c2a06, &instance) >= 0) {
            /* held in a register from its lock to its unlock (0xebb8f2, read at
             * 0xebb96b and 0xebb974); the release takes it anew (0xebb99e) */
            SndxInstance05a8e008 *const locked = instance; /* derived name */
            sndxInstanceLock(locked);
            *progress = 1.0f;
            if (locked->unknown450 < locked->unknown454)
                *progress = locked->unknown450 / locked->unknown454;
            sndxInstanceUnlock(locked);
            sndxInstanceRelease(instance);
        }
        sndxLeave(current, next);
    }
}

extern const char D_15c2a12[]; /* "CancelKeep" */
extern const char D_15c2a1d[]; /* "sceSndxInstanceCancelKeep" */

/* derived name: sceSndxInstanceCancelKeep's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceCancelKeepLocked(int handle) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int done = FUN_00ed8e50(handle, 8, 0, false, D_15c2a12);
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceCancelKeep (the name it traces): command 8 of the instance
 * of `handle` */
void FUN_00ed7180(int handle) /* derived name */
{
    const int result = sndxInstanceCancelKeepLocked(handle);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2a1d, D_15c2950,
                     handle);
}

/* derived names: a play request of an instance (FUN_00eda6d0's first
 * parameter): its size, the resource and the request's index in it, and the
 * kind at +0x15 (0x80 here; 2 carries a pointer at +0x30) */
struct SndxPlayRequest00eda6d0 { /* derived name */
    u64 size;                    /* +0x0 */
    u32 resource;                /* +0x8 */
    s32 unknownC;                /* +0xc */
    s32 unknown10;               /* +0x10 */
    u8 unknown14;                /* +0x14 */
    u8 kind;                     /* +0x15 */
    u16 request;                 /* +0x16 */
    u32 unknown18[4];            /* +0x18 */
    s32 index;                   /* +0x28 */
};

int FUN_00eda6d0(SndxPlayRequest00eda6d0 *play, u32 request); /* derived name */
int FUN_00efc7a0(u32 id, const char *name, u32 *resource);    /* derived name */

static const u32 kTraceFailure = 0x100000; /* derived name: a call that failed */

/* volatile: no code of the executable stores to it (as D_5a8e0b0) */
extern volatile s32 D_5a8e0d0; /* derived name */

/* derived name: request `request` of the resource played, the `index`th of
 * its requests */
static inline int sndxInstancePlay(u32 resource, s32 index, u32 request) /* derived name */
{
    SndxPlayRequest00eda6d0 play;
    play.size = sizeof(play);
    play.resource = resource;
    play.kind = 0x80;
    play.unknown10 = -1;
    play.unknown14 = 0xff;
    play.request = request;
    play.unknownC = 0;
    play.unknown18[0] = 0;
    play.unknown18[1] = 0;
    play.unknown18[2] = 0;
    play.unknown18[3] = 0;
    play.index = index;
    return FUN_00eda6d0(&play, request);
}

extern const char D_15c28e0[]; /* "sceSndxInstancePlay" */
extern const char D_15c28f4[]; /* "H U X" */

/* derived name: sndxInstancePlay under the API lock (-3 when the runtime is
 * not running, or stopped while it ran) */
static inline int sndxInstancePlayLocked(u32 resource, s32 index, u32 request) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int result = sndxInstancePlay(resource, index, request);
    if (sndxLeave(current, next) != 0)
        return -3;
    return result;
}

/* sceSndxInstancePlay (the name it traces): request `request` of the
 * resource played; its result, traced also as a failure when negative */
int FUN_00ed6a80(u32 resource, u32 request) /* derived name */
{
    const int result = sndxInstancePlayLocked(resource, 0, request);
    if (result < 0 && ((D_179efa0 & kTraceFailure) || D_5a8e0d0 != 0)) {
        FUN_00ef9ba0(0, kTraceFailure, __builtin_return_address(1), result, D_15c28e0, D_15c28f4,
                     resource, 0, request);
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c28e0, D_15c28f4,
                     resource, 0, request);
    }
    return result;
}

extern const char D_15c28fa[]; /* "Unknown request name (%s)\n" */
extern const char D_15c2915[]; /* "sceSndxInstancePlayByName" */
extern const char D_15c292f[]; /* "H T X" */

/* sceSndxInstancePlayByName (the name it traces): the request of `name` in
 * the resource of `handle` played (an unknown name reported, line 3352) */
/* derived name: the request of `name` in the resource of `handle` played
 * (an unknown name reported, line 3352) */
static inline int sndxInstancePlayByName(u32 handle, const char *name,
                                         u32 request) /* derived name */
{
    u32 resource;
    const int index = FUN_00efc7a0(handle, name, &resource);
    if (index < 0)
        return FUN_00ed8740(index, 0, 3352, D_15c28fa, name);
    return sndxInstancePlay(resource, index, request);
}

/* derived name: sndxInstancePlayByName under the API lock (-3 when the
 * runtime is not running, or stopped while it ran) */
static inline int sndxInstancePlayByNameLocked(u32 handle, const char *name,
                                               u32 request) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int result = sndxInstancePlayByName(handle, name, request);
    if (sndxLeave(current, next) != 0)
        return -3;
    return result;
}

/* sceSndxInstancePlayByName (the name it traces): the request of `name` in
 * the resource of `handle` played; its result, traced also as a failure when
 * negative */
int FUN_00ed6c20(u32 handle, const char *name, u32 request) /* derived name */
{
    const int result = sndxInstancePlayByNameLocked(handle, name, request);
    if (result < 0 && ((D_179efa0 & kTraceFailure) || D_5a8e0d0 != 0)) {
        FUN_00ef9ba0(0, kTraceFailure, __builtin_return_address(1), result, D_15c2915, D_15c292f,
                     handle, name, request);
    }
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0) {
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2915, D_15c292f,
                     handle, name, request);
    }
    return result;
}

/* derived name: the crossfaders an instance has (FUN_00ed7e60 checks an
 * index against it) */
extern u32 D_179ef94;

extern const char D_15c2d01[]; /* "Invalid xfader parameter (%d)\n" */
extern const char D_15c2d20[]; /* "ClearXfader" */
extern const char D_15c2d2c[]; /* "sceSndxInstanceClearXfader" */
extern const char D_15c2a37[]; /* "H U" */

/* derived name: sceSndxInstanceClearXfader's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceClearXfaderLocked(int handle, u32 xfader) /* derived name */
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
        done = FUN_00ed8740(-7, 0, 5662, D_15c2d01, xfader);
    } else {
        done = FUN_00ed88e0(handle, true, D_15c2d20, &instance);
        if (done >= 0) {
            sndxInstanceLock(instance);
            if (instance->xfaderMask & (1ULL << xfader)) {
                FUN_00f0d330(&instance->xfaders[xfader]);
                instance->xfaderMask &= ~(1ULL << xfader);
            }
            sndxInstanceUnlock(instance);
            sndxInstanceRelease(instance);
        }
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceClearXfader (the name it traces): crossfader `xfader` of
 * the instance of `handle` let go when it is in use, under the instance's
 * lock; an index past the crossfaders is reported (line 5662) */
void FUN_00ed7e60(int handle, u32 xfader) /* derived name */
{
    const int result = sndxInstanceClearXfaderLocked(handle, xfader);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2d2c, D_15c2a37,
                     handle, xfader);
}

int FUN_00efab60(u32 id, Object00efb0a0 **object); /* derived name */
int FUN_00f0a310(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, const char *text,
                 float value); /* derived name */

static const u32 kNoResource = 0xffffffff; /* derived name */

extern const char D_15c2c36[]; /* "SetVariableByIdF" */
extern const char D_15c2c47[]; /* "sceSndxInstanceSetVariableByIdF" */
extern const char D_15c2c67[]; /* "H H U F" */

/* derived name: sceSndxInstanceSetVariableByIdF's work under the API lock (-3 when the runtime
 * is not running, or stopped while it ran) */
static inline int sndxInstanceSetVariableByIdFLocked(int handle, u32 resource, u32 id,
                                                     float value) /* derived name */
{
    SndxInstance05a8e008 *instance;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    int done = FUN_00ed88e0(handle, true, D_15c2c36, &instance);
    if (done >= 0) {
        if (resource != kNoResource) {
            Object00efb0a0 *object;
            done = FUN_00efab60(resource, &object);
            if (done >= 0) {
                done = FUN_00f0a310(&instance->scope, object, id, 0, value);
                sndxObjectRelease(object);
            }
        } else if (instance->object) {
            done = FUN_00f0a310(&instance->scope, instance->object, id, 0, value);
        } else {
            done = -11;
            for (u32 i = 0; i < 4; ++i) {
                Object00efb0a0 *object;
                if (FUN_00efab60(instance->resources[i], &object) >= 0) {
                    FUN_00f0a310(&instance->scope, object, id, 0, value);
                    done = 0;
                    sndxObjectRelease(object);
                    break;
                }
            }
        }
        sndxInstanceRelease(instance);
    }
    if (sndxLeave(current, next) != 0)
        return -3;
    return done;
}

/* sceSndxInstanceSetVariableByIdF (the name it traces): variable `id` of
 * the instance of `handle` set to `value`, as the object of `resource` has
 * it (kNoResource: the instance's own object, or else the first of its
 * resources that has an object: -11 when none has) */
// NONMATCHING: the unit's own -O2 fully unrolls the 4-pass loop over the resources (LoopUnroll needs
// a constant trip count, LoopUnrollPass.cpp:776; the link's pipeline has no unroll), the base keeps it
// with the bound an immediate (`inc r15; cmp r15, 3; jbe` at 0xed7d04, the index 64-bit, the -11
// set in the latch): the bytes show no field or count the bound is read from. Also left: the base's
// own copy of the instance's release after a failed FUN_00efab60, registers of handle and resource
int FUN_00ed7b50(int handle, u32 resource, u32 id, float value) /* derived name */
{
    const int result = sndxInstanceSetVariableByIdFLocked(handle, resource, id, value);
    if ((D_179efa0 & kTraceInstance) || D_5a8e0c4 != 0)
        FUN_00ef9ba0(0, kTraceInstance, __builtin_return_address(1), result, D_15c2c47, D_15c2c67,
                     handle, resource, id, value);
    return result;
}
