/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_soldiers00481ec0.h"

/* FUN_00488d80: false for no object; the time read once, before the lock */
// NONMATCHING: 11/125 single-unit, 511 bytes against 488 (two compiles). Left: the object kept in
// r14 across the lock in the base (spilled to the frame here, r14 holding the wait's flag address);
// before the lock the base reads the time first (0x488daa) where the claim's time is read first
// here; in the taking branch the base stores the time before `mov cl, 1` (0x488f2c)
bool Object00481ec0::FUN_00488d80(const Object016b9108 *object)
{
    const float now = time44;
    if (!object)
        return false;
    if (claimedTime + 1.0f > now && !(claimed == object->name))
        return false;
    lock.lock();
    bool taken;
    if (claimedTime + 1.0f > now) {
        taken = object->name == claimed;
    } else {
        claimed = object->name;
        claimedTime = now;
        taken = true;
    }
    lock.unlock();
    return taken;
}

/* FUN_00488f70: false for no object */
// NONMATCHING: 114 of 117 instructions, 452 bytes against 456 (round 2996D, a mini of 121 units; the single unit
// has the same size). Left: the base reads the held name again from the object for the assignment (`cmp [rbx+0xd8],
// ecx` at 0x4890a5) after the two stores, where the name read for the first test is used again here; the stores are
// to other offsets of the same object. Refuted: the test as a member in another unit, in line at the link (r874: the
// link joins the two loads)
bool Object00481ec0::FUN_00488f70(const Object016b9108 *object, float value)
{
    if (!object)
        return false;
    lock.lock();
    bool taken;
    if (held.index && !(held == object->name) && value + 2.0f >= heldValue) {
        taken = false;
    } else {
        heldTime = time44;
        heldValue = value;
        held = object->name;
        taken = true;
    }
    lock.unlock();
    return taken;
}
