/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba7c0.h"

void FUN_00d56ed0(Object016ba7c0 *object); /* derived name */

/* derived names: the object at 0x5938c40 holds at +0x100 the list the
 * constructor below adds its object to (FUN_00d62e30) */
struct List00d62e30; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    List00d62e30 *unknown100; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00d62e30.cpp);
 * the reference is passed by value (a temporary at [rbp-0x28]). With its
 * body in the module the reference is known unchanged after the call, so
 * the base's split of the call at the null test of `this` follows */
int FUN_00d62e30(List00d62e30 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor (FUN_00d56c70): the base built from the
 * name, the second base and the members cleared, then the object adds a
 * reference to itself to the list the object at 0x5938c40 holds at +0x100
 * (Object016d1e20's shape, leaf_00ceae70.cpp). Its creator FUN_00d56b10
 * calls it. */
Object016ba7c0::Object016ba7c0(const Name &name)
    : Object016b9108(name), held38(), name40(), signal48(0)
{
    FUN_00d62e30(D_5938c40->unknown100, AtomicRef0045c470<Object016b9108>(this));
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
