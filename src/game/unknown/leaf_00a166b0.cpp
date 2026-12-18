/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_math.h"

/* derived names: the object FUN_009fa9f0 reaches at +0x68 of the record at
 * +0x38 of the record at +0x108 of its world (0x9fccb4 to 0x9fccc8): an
 * array of four-float values at +0x150 and the lock of it at +0x1b8
 * (0xa166e1); the rest is not traced */
struct Object00a166b0 { /* derived name */
    u8 unknown0[0x150];
    Array05943280<Float4> values; /* +0x150 */
    u8 unknown168[0x50];
    Lock059458a4 lock; /* +0x1b8 */
};

/* derived name: a copy of the value appended to the object's values under
 * its lock (the push out of line, FUN_00a16fa0 in leaf_00a16fa0.cpp) */
void FUN_00a166b0(Object00a166b0 *object, const Float4 &value)
{
    object->lock.lock();
    object->values.push(value);
    object->lock.unlock();
}
