/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016ba7c0.h"

void FUN_00d56ed0(Object016ba7c0 *object); /* derived name */

/* derived names: the object at 0x5938c40 holds at +0x100 the sound manager,
 * to whose list the constructor below adds its object (FUN_00d62e30: with its
 * body in the module the reference is known unchanged after the call, so the
 * base's split of the call at the null test of `this` follows) */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Object016ba8e0 *sound; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: the constructor (FUN_00d56c70): the base built from the
 * name, the second base and the members cleared, then the object adds a
 * reference to itself to the list the object at 0x5938c40 holds at +0x100
 * (Object016d1e20's shape, leaf_00ceae70.cpp). Its creator FUN_00d56b10
 * calls it. */
Object016ba7c0::Object016ba7c0(const Name &name)
    : Object016b9108(name), held38(), name40(), signal48(0)
{
    D_5938c40->sound->FUN_00d62e30(AtomicRef0045c470<Object016b9108>(this));
}

Object016ba7c0::~Object016ba7c0()
{
    FUN_00d56ed0(this);
}

/* derived name: the object closed (called by its destructor and by
 * FUN_00d5fb70 and FUN_00d61250): the signal at +0x48 set and let go, the
 * held object's buffer reset and the reference to it exchanged for none,
 * then the name dropped */
void FUN_00d56ed0(Object016ba7c0 *object)
{
    if (object->signal48) {
        object->signal48->done8 = 1;
        object->signal48 = 0;
    }
    if (Source00d56ed0 *source = object->held38.get()) {
        source->buffer28.reset();
        object->held38.clear();
    }
    object->name40.release();
}
