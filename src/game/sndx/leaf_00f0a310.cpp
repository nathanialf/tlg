/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: functions of the runtime's variables (sndx_variable.c,
 * named by the file's report FUN_00f0b0a0): a variable is an item of group 0
 * (a resource's own) or 1 (a global one) of a resource's object. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c47ec[]; /* the source file's path (sndx_variable.c) */
extern const char
    D_15c46fd[]; /* "The variable (ID=%d) is not defined in the resource (handle=%d)\n" */
extern const char D_15c473e[]; /* "Unknown global variable name (%s)\n" */
extern const char D_15c4761[]; /* "Unknown global variable ID (%d)\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00f0b0a0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c47ec, line, format, args);
        va_end(args);
    }
    return code;
}

struct Scope00f0ab60; /* derived name: whose values a variable is read and written in */

int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */
int FUN_00efac60(u32 group, u32 key, const char *name, Object00efb0a0 **object,
                 Item00efac60 **item); /* derived name */
int FUN_00f0ab60(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item, void *unknown,
                 float value); /* derived name */
void FUN_00f0b180(Scope00f0ab60 *scope, u32 handle, Item00efac60 *item,
                  float *value); /* derived name */

static const u32 kNoHandle = 0xffffffff; /* derived name */

/* derived name: a variable of a resource written in a scope: the
 * resource's own item of the id, or else the first resource's that has it
 * (line 543 reports that none has); -7 without a resource */
// NONMATCHING: 146/150, same size: one place, the value's reload before the
// first FUN_00f0ab60 call (`vmovss xmm0, [rbp - 0x4c]`) is the last of the
// call's four argument moves in the base and the first in the build (a spill
// reload's place; not chased). FUN_00f0a510, the same body with no float, is equal.
int FUN_00f0a310(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, void *unknown,
                 float value) /* derived name */
{
    int result = -7;
    if (object) {
        FUN_00efb0a0(object);
        Object00efb0a0 *held;
        Item00efac60 *item = itemByKey(object, 0, id);
        if (item) {
            result = FUN_00f0ab60(scope, object->handle->id, item, unknown, value);
        } else if (FUN_00efac60(0, id, 0, &held, &item) >= 0) {
            result = FUN_00f0ab60(scope, held ? held->handle->id : kNoHandle, item, unknown, value);
            sndxObjectReadUnlock(held);
            sndxObjectRelease(held);
        } else {
            result = FUN_00f0b0a0(-11, 0, 543, D_15c46fd, id, object->handle->id);
        }
        sndxObjectReadUnlock(object);
    }
    return result;
}

/* derived name: a variable of a resource read in a scope (0 through `value`
 * first), found as FUN_00f0a310 finds it (line 581) */
void FUN_00f0a510(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id,
                  float *value) /* derived name */
{
    if (value)
        *value = 0.0f;
    if (object) {
        FUN_00efb0a0(object);
        Object00efb0a0 *held;
        Item00efac60 *item = itemByKey(object, 0, id);
        if (item) {
            FUN_00f0b180(scope, object->handle->id, item, value);
        } else if (FUN_00efac60(0, id, 0, &held, &item) >= 0) {
            FUN_00f0b180(scope, held ? held->handle->id : kNoHandle, item, value);
            sndxObjectReadUnlock(held);
            sndxObjectRelease(held);
        } else {
            FUN_00f0b0a0(-11, 0, 581, D_15c46fd, id, object->handle->id);
        }
        sndxObjectReadUnlock(object);
    }
}

/* derived name: a global variable written, by its name or else its id, in
 * no scope: the first resource's that has it in group 1, then in group 0
 * (lines 704 and 706 report that none has) */
int FUN_00f0a6f0(u32 id, const char *name, void *unknown, float value) /* derived name */
{
    Object00efb0a0 *held;
    Item00efac60 *item;
    int result;
    if (FUN_00efac60(1, id, name, &held, &item) >= 0 ||
        FUN_00efac60(0, id, name, &held, &item) >= 0) {
        result = FUN_00f0ab60(0, kNoHandle, item, unknown, value);
        sndxObjectReadUnlock(held);
        sndxObjectRelease(held);
    } else if (name) {
        result = FUN_00f0b0a0(-11, 0, 704, D_15c473e, name);
    } else {
        result = FUN_00f0b0a0(-11, 0, 706, D_15c4761, id);
    }
    return result;
}

/* derived name: a global variable read by its id in no scope (0 through
 * `value` first), found as FUN_00f0a6f0 finds it (line 735) */
void FUN_00f0a840(u32 id, float *value) /* derived name */
{
    if (value)
        *value = 0.0f;
    Object00efb0a0 *held;
    Item00efac60 *item;
    if (FUN_00efac60(1, id, 0, &held, &item) < 0 && FUN_00efac60(0, id, 0, &held, &item) < 0) {
        FUN_00f0b0a0(-11, 0, 735, D_15c4761, id);
        return;
    }
    FUN_00f0b180(0, kNoHandle, item, value);
    sndxObjectReadUnlock(held);
    sndxObjectRelease(held);
}
