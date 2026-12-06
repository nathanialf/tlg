/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: an object with a lock word at +0x18 (sndxSpinLock's) */
struct Object00f00860 { /* derived name */
    u8 unknown0[0x18];
    s32 lock; /* +0x18 */
    u8 unknown1c[0x54];
    u64 queued;   /* +0x70 */
    u64 capacity; /* +0x78 */
    u8 unknown80[0x38];
    u8 active; /* +0xb8 */
};

int FUN_00f01270(Object00f00860 *object); /* derived name; 0xf01270, not traced */

/* derived name: FUN_00f01270's result on the object under its lock; -7
 * without an object */
int FUN_00f00860(Object00f00860 *object) /* derived name */
{
    if (!object)
        return -7;
    sndxSpinLock(&object->lock);
    const int result = FUN_00f01270(object);
    sndxSpinUnlock(&object->lock);
    return result;
}

void FUN_00f01b30(Object00f00860 *object, int unknown1,
                  void *unknown2); /* derived name; not traced */

/* derived name: FUN_00f01b30 on the object with 0 and the argument, under
 * its lock; 0, -7 without an object */
int FUN_00f00bf0(Object00f00860 *object, void *unknown1) /* derived name */
{
    if (!object)
        return -7;
    sndxSpinLock(&object->lock);
    FUN_00f01b30(object, 0, unknown1);
    sndxSpinUnlock(&object->lock);
    return 0;
}

/* derived name: what FUN_00f01b30 fills in (0x40 bytes) */
struct State00f00ae0 { /* derived name */
    u8 unknown0[0x10];
    u64 unknown10; /* +0x10 */
    u8 unknown18[0x28];
};

/* derived name: the object's state taken by FUN_00f01b30 under its lock,
 * its word at +0x10 given back when there is a place for it; 0, -7 without
 * an object */
// NONMATCHING: the returned 0 is formed after the store (`xor eax, eax` in the join) and the
// canary's GOT load before the test; the base the other way round (4 instructions)
int FUN_00f00ae0(Object00f00860 *object, u64 *value) /* derived name */
{
    if (!object)
        return -7;
    State00f00ae0 state;
    sndxSpinLock(&object->lock);
    FUN_00f01b30(object, 0, &state);
    sndxSpinUnlock(&object->lock);
    if (value)
        *value = state.unknown10;
    return 0;
}

void FUN_00f01cb0(Object00f00860 *object, u64 room); /* derived name; not traced */

/* derived name: the smaller of two counts */
static inline u32 smaller(u32 a, u32 b)
{
    return a < b ? a : b;
}

/* derived name: up to `count` taken off what the object has queued, under
 * its lock: FUN_00f01cb0 told the room there is then, when there is any,
 * and FUN_00f01270 run while the object is active */
void FUN_00f00cf0(Object00f00860 *object, u64 count) /* derived name */
{
    if (!object)
        return;
    sndxSpinLock(&object->lock);
    const u64 queued = object->queued;
    const u32 taken = smaller(count, queued);
    object->queued = queued - taken;
    if (object->capacity > object->queued)
        FUN_00f01cb0(object, object->capacity - object->queued);
    if (object->active)
        FUN_00f01270(object);
    sndxSpinUnlock(&object->lock);
}
