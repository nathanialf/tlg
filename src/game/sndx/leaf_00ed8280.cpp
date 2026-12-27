/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"

extern const char D_15251ec[]; /* "" */

int FUN_00efb0a0(Object00efb0a0 *object);                 /* derived name */
bool FUN_00ed1fc0(const char *text, const char *pattern); /* derived name */

/* derived name: whether an instance passes the filter's tests other than
 * bit 0's; the name's under a reader of the instance's object */
static inline bool passes(SndxInstance05a8e008 *instance, const Filter00ed8280 *filter)
{
    if (filter->flags & 4) {
        FUN_00efb0a0(instance->object);
        Object00efb0a0 *object = instance->object;
        const bool matched = FUN_00ed1fc0(
            instance->unknown40 ? reinterpret_cast<const char *>(
                                      reinterpret_cast<s64>(object->base) + instance->unknown40)
                                : D_15251ec,
            filter->pattern);
        sndxObjectReadUnlock(object);
        if (!matched)
            return false;
    }
    const u32 flags = filter->flags;
    if ((flags & 2) && instance->unknown34 != filter->unknown4)
        return false;
    if ((flags & 8) && !(instance->categoryFlags & filter->categories))
        return false;
    if ((flags & 0x80000000) && !(instance->unknownD0 & 0x8000))
        return false;
    if ((flags & 0x10) &&
        (instance->unknown34 != filter->unknown4 || instance->unknownF3 != filter->unknown14 ||
         instance->unknown100 != filter->unknown18))
        return false;
    return true;
}

/* derived names: lists up to `capacity` instances of the block's chain that
 * pass the filter (all of them without one or with its bit 0), passing over
 * those with bit 6 of +0x138 when `skipHeld`, under the block's reader
 * count; returns how many passed, the ones past the capacity counted too.
 * FUN_00ed52a0, FUN_00ed6610 and FUN_00ed8820 call it */
// NONMATCHING: 2 compiles (round 1504D), 219 lines for 199: every test and call the base's in its order, the
// filtered loop as the base's but registers (the base keeps skipHeld in r13 and spills the array and the capacity
// at the loop, here skipHeld at the entry). Left: the loop over every instance is unswitched on skipHeld here and
// rotated; the base keeps the test in each pass and the loop unrotated (`jmp` to its test). Lead: one loop with
// the filter's `all` tested inside, LoopUnswitch's budget (LoopUnswitch.cpp, countLoop's MaxSize over the loop's
// size) spent on it first, so skipHeld is not unswitched in either copy
u32 FUN_00ed8280(SndxInstance05a8e008 **instances, u32 capacity, Filter00ed8280 *filter,
                 bool skipHeld)
{
    sndxReadLock(&D_5a8e008->readers);
    u32 count = 0;
    if (filter && !(filter->flags & 1)) {
        for (SndxInstance05a8e008 *instance = D_5a8e008->used.prev->instance; instance;
             instance = instance->link.prev->instance) {
            if (skipHeld && (instance->parameters.unknown28 & 0x40))
                continue;
            if (!passes(instance, filter))
                continue;
            if (count < capacity)
                instances[count] = instance;
            ++count;
        }
    } else {
        for (SndxInstance05a8e008 *instance = D_5a8e008->used.prev->instance; instance;
             instance = instance->link.prev->instance) {
            if (skipHeld && (instance->parameters.unknown28 & 0x40))
                continue;
            if (count < capacity)
                instances[count] = instance;
            ++count;
        }
    }
    sndxReadUnlock(&D_5a8e008->readers);
    return count;
}
