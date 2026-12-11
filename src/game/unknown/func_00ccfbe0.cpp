/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00ccfd00.h"

/* derived names: the object at 0x5938c40 holds at +0xb0 the lists the
 * constructor below adds its object to (FUN_00ce2900, leaf_00ce2900.cpp) */
struct List00ce22e0; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    List00ce22e0 *unknownb0; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00ce2900.cpp) */
void FUN_00ce2900(List00ce22e0 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor: the base built from the name, the links
 * null, the kind, the peer null and the two 1e9 values, then the object
 * puts itself in its class's list (Object016d1e20's shape,
 * leaf_00ceae70.cpp); the derived classes' creators call it */
Object00ccfd00::Object00ccfd00(const Name &name, int kind)
    : Object016b9108(name), kind(kind), peer40(0), maxLinearImpulse(1e9f), maxAngularImpulse(1e9f),
      unknown50(0)
{
    FUN_00ce2900(D_5938c40->unknownb0, AtomicRef0045c470<Object016b9108>(this));
}
