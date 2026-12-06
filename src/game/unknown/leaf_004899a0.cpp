/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* the record at +0x900 of the record at +0x38 of the object the pointer at
 * 0x57c9390 holds (leaf_004816c0.cpp's): the node it holds at +0x1e8 and
 * that node's Name at +0x1f0 */
struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x1e8];
    AtomicRef0045c470<Object016b85e0> held1e8; /* +0x1e8 */
    Name name1f0;                              /* +0x1f0 */
};

extern Name D_57d6b8c;                /* derived name */
extern const Type00503fb0 *D_57d6660; /* derived name: the parent's type */

/* derived name: the record's node replaced: the node it held, marked 0x80 in
 * its +0x24 when bit 0 is set there, is let go; a new node is marked 0x800,
 * made a child of the object the Name at 0x57d6b8c names (of the type
 * D_57d6660 points to, usable by this thread) and its Name kept at +0x1f0
 * (FUN_0046ad70 calls it from a script) */
void FUN_004899a0(Member057c9390_38_900 *self, Object016b85e0 *node,
                  const Name &name) /* derived name */
{
    if (Object016b85e0 *held = self->held1e8.get()) {
        if (held->unknown24 & 1)
            held->unknown24 |= 0x80;
        self->held1e8.clear();
    }
    if (node) {
        node->unknown24 |= 0x800;
        FUN_00c55dd0(node, findNamedOf<Object016b85e0>(D_57d6b8c, D_57d6660), 0);
        self->name1f0 = name;
    }
    self->held1e8.set(node);
}
