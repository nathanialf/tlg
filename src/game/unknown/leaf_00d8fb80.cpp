/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived names: an object with a source at +0x2e0 and two counted
 * references, the current copy at +0x2f0 and the one before it at +0x2f8.
 * Its class is not traced. */
struct Object00d8fb80 { /* derived name */

    /* with no previous copy the current one is both. A function of its own:
     * its exchange's first attempt takes the null the test found (`xor eax,
     * eax; lock cmpxchg [r15], rcx; je` at 0xd8fd42, cookbook 17261) */
    void keepFirst() /* derived name */
    {
        if (!previous.get())
            previous.set(current.get());
    }

    u8 unknown0[0x2e0];
    Object016b9108 *source; /* +0x2e0 */
    u8 unknown2e8[0x8];
    AtomicRef0045c470<Object016b9108> current;  /* +0x2f0 */
    AtomicRef0045c470<Object016b9108> previous; /* +0x2f8 */
};

/* derived name: the current copy becomes the previous one and a new copy of
 * the source is made (FUN_00cb8ac0 with the next value of the counter, as
 * the script's "Clone", FUN_00e768a0; none when there is no source or its
 * type may not be copied); with no previous copy the new one is both. Its
 * caller is FUN_00d34e50. */
void FUN_00d8fb80(Object00d8fb80 *self) /* derived name */
{
    self->previous.set(self->current.get());
    Object016b9108 *copy = 0;
    Object016b9108 *source = self->source;
    if (source && !(source->type->flags & 2))
        copy = FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    self->current.set(copy);
    self->keepFirst();
}
