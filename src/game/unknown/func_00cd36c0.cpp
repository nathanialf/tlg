/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9330.h"

/* derived names: the object at 0x5938c40 holds at +0xb0 the lists the
 * constructor below adds its object to (FUN_00ce2780, leaf_00ce2780.cpp) */
struct List00ce22e0; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    List00ce22e0 *unknownb0; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00ce2780.cpp) */
void FUN_00ce2780(List00ce22e0 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor (tlg_game_object016b9330.h) */
Object016b9330::Object016b9330(const Name &name, int kind)
    : Object016b9108(name), unknown38(-1e6f), unknown3c(1e6f), kind(kind), link48(0)
{
    FUN_00ce2780(D_5938c40->unknownb0, AtomicRef0045c470<Object016b9108>(this));
}
