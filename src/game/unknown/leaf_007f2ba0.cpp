/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: FUN_007f1e60's object: its nodes by name at +0xde0; the
 * rest is not traced */
struct Owner007f2ba0 { /* derived name */
    u8 unknown0[0xde0];
    NameTable<Entry007f2ba0, 1024> nodes; /* +0xde0 */
};

/* the table's removal is compiled in the table's unit (leaf_007f2ba0_nodes.cpp) and arrives at the
 * link: the unit stage still sees one call on the found path, so the empty local's release is
 * threaded away on the other (0x7f2bf7 to 0x7f2e62) */
extern template void NameTable<Entry007f2ba0, 1024>::remove(unsigned);

/* derived name: the node of a name, when there is one, handed to
 * FUN_00c57220 (held by a reference of its own, set by compare-and-swap)
 * and its entry taken out of the table */
void FUN_007f2ba0(Owner007f2ba0 *self, const Name &name) /* derived name */
{
    AtomicRef0045c470<Object016b85e0> node;
    if (Entry007f2ba0 *entry = self->nodes.find(name.index)) {
        node = entry->node;
        FUN_00c57220(node.get());
        self->nodes.remove(name.index);
    }
}
