/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_007f2ba0: one jump target: when the name is not found the base goes straight to the stack check (the empty local's release threaded away, 0x7f2bf7); the build goes to the release's null test. The local declared in the found branch, or an early return, does not give it. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: an entry of a table of 1024 buckets whose value is a
 * node held by a reference another thread may replace: the hash, the
 * name, the node, the next entry; 0x18 bytes */
struct Entry007f2ba0 {                      /* derived name */
    u32 hash;                               /* +0x0 */
    Name name;                              /* +0x4 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    Entry007f2ba0 *next;                    /* +0x10 */
};

/* derived names: FUN_007f1e60's object: its nodes by name at +0xde0; the
 * rest is not traced */
struct Owner007f2ba0 { /* derived name */
    u8 unknown0[0xde0];
    NameTable<Entry007f2ba0, 1024> nodes; /* +0xde0 */
};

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
