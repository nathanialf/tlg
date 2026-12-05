/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108_inline.h"

/* derived names: the object at 0x5938c40 holds at +0xb0 the list the
 * constructor below adds its object to (FUN_00ce2160), as
 * leaf_00ceae70.cpp's */
struct List00ce22e0; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    List00ce22e0 *unknownb0; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00ce2160.cpp);
 * the reference is passed by value (a temporary at [rbp-0x28]). With its
 * body in the module the reference is known unchanged after the call, so
 * the base's split of the call at the null test of `this` follows */
void FUN_00ce2160(List00ce22e0 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor: the base built from the name, the members
 * cleared (the second base's before the vptr), the radius 0.01, then the object adds a reference to itself to
 * the list the object at 0x5938c40 holds at +0xb0 (Object016d1e20's shape,
 * leaf_00ceae70.cpp). Its creator FUN_00cfb1f0 calls it. */
Object016d2068::Object016d2068(const Name &name)
    : Object016b9108(name), convexRadius(0.01f), maxVerts(0)
{
    FUN_00ce2160(D_5938c40->unknownb0, AtomicRef0045c470<Object016b9108>(this));
}
