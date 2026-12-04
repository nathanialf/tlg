/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_node.h"
#include "tlg_game_table0135b360.h"

/* derived names: a node the ring walks hands to its owner (FUN_00c09c50):
 * one of the counted root's (the count at +0x8, its name at +0xc) with a
 * kind at +0x24, as Node583950 */
struct Walked00c09c50 : Object016b9108 { /* derived name */
    int kind;                            /* +0x24 */
};

/* derived names: the node FUN_00c09c50 is given: references to the nodes
 * it lists at +0x50, their count at +0x58 */
struct Node00c09c50 { /* derived name */
    u8 unknown0[0x50];
    Array05943280<Ref00503fb0<Walked00c09c50>> listed; /* +0x50 */
};

/* derived names: a node found in the owner's list whose ring holds nodes it
 * has not walked (as FUN_00c01cc0's): the ring's entries from the first to
 * the last are copied, then each node is handed to the handler of its kind
 * by an owner like this one over the entry's list; when the first one was
 * handled and the node lists it, its name goes into the owner's table at
 * +0x118 beside the empty name while the table's +0x14 is set (or'ed into
 * its +0x1c first). The owner's current index is put back. Returns 0.
 * Handler unknown. */
// NONMATCHING: 91/226 in the module (FUN_00c01cc0's walk). Not traced.
int FUN_00c09c50(FrameOwnerBase583950 *self, Node00c09c50 *node) /* derived name */
{
    const unsigned current = self->cursor.current;
    WalkRing583950 *value =
        self->cursor.select(node) ? reinterpret_cast<WalkRing583950 *>(self->cursor.value()) : 0;
    if (!value)
        return 0;
    if (value->walked != value->last) {
        Walked00c09c50 *nodes[16];
        NodeList583950 *lists[16];
        const unsigned first = value->first;
        const unsigned end = value->last + 1;
        const unsigned count = end - first;
        unsigned taken = 0;
        for (unsigned i = first; i < end; ++i)
            nodes[taken++] = reinterpret_cast<Walked00c09c50 *>(value->nodes[i & 15]);
        taken = 0;
        for (unsigned i = first; i < end; ++i)
            lists[taken++] = value->lists[i & 15];
        for (unsigned i = 0; i < count; ++i) {
            FrameOwnerBase583950 owner(*self, lists[i], 0);
            Walked00c09c50 *walked = nodes[i];
            if (walked && walked->kind) {
                Handler583950 handler = owner.handlers[walked->kind];
                if (handler) {
                    handler(&owner, walked);
                    if (i == 0 && node->listed.contains(Ref00503fb0<Walked00c09c50>(walked))) {
                        Table0135b360 *table = self->table118;
                        if (table->unknown14) {
                            table->unknown1c |= table->unknown14;
                            self->table118->add(walked->name, Name());
                        }
                    }
                }
            }
        }
    }
    self->cursor.current = current;
    return 0;
}
