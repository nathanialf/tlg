/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the value a ring keeps beside the entry it goes to: the
 * conditions that let the walk go on, their count and the mode they are
 * joined in (FUN_00c0f8b0) */
struct Transition00c10330 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b9108 **children; /* +0x28 */
    unsigned count;            /* +0x30 */
    u8 unknown34[0x20];
    int mode; /* +0x54 */
};

/* derived names: the list a node is walked over, made when it is entered
 * (0xc0e890, not written); the default handler of kind 40 (0xc0a000, a
 * handler of the tables FUN_00525530 fills); the properties a node's value
 * in a list writes into the walker's table (leaf_00c11cf0.cpp) */
NodeList583950 *FUN_00c0e890(FrameOwnerBase583950 *self, Node583950 *node);
int FUN_00c0a000(Owner583950 *self, void *node);
void FUN_00c11cf0(FrameOwnerBase583950 *self, Node583950 *node,
                  NodeList583950 *list); /* derived name */

/* derived name: one step of a ring's walk: the last entry entered when it
 * was not (its list made and kept); then, when the next entry is there and
 * not yet entered, its transition's conditions tested first when it has
 * any (the last entry's node at +0x58 dispatched by an owner over the
 * entry's list, with the walker's handlers at +0x128 or a table of the
 * default handler of kind 40 alone, the node's properties written, then
 * the conditions run): the next entry entered, made the last, and the
 * last node's name added to the walker's names */
// NONMATCHING: 37/207, 919/971 bytes in a mini with frame_owner583950.cpp (3 compiles; rows c020e0 and c01cc0
// equal in the same mini): the owner's copy (its handlers the walker's +0x128 or the default table, the
// builder's where null), the cursor kept across the handler, the conditions' mode read first are the
// base's; left: (1) the default handler's address is a GOT load here (`mov rcx, [rip]`), a `lea` in the
// base: FUN_00c0a000 has no body in the tree; (2) the context is spilled at entry here, kept in r8 in the
// base with the four callee-saved registers rotated around the first FUN_00c0e890 call (0xc103be); the
// transition in r12 in the base, the list in the frame; (3) +0x1cc read before the ring's stores in the
// base (0xc1067d), after them here. Round 1404D: the owner built with the constructor as declared and its
// handlers assigned after (the base's inlined copy selects them with a cmove, 0xc104da: a finding for the
// constructor, notes.md), FUN_00c0f8b0 called with the context directly; FUN_00c11cf0's one declaration
// is its draft's (leaf_00c11cf0.cpp)
void FUN_00c10330(FrameOwnerBase583950 *self, void *context,
                  WalkRing583950 *ring) /* derived name */
{
    Node583950 *current = ring->last < ring->walked ? ring->nodes[ring->last & 15] : 0;
    Node583950 *next = 0;
    Transition00c10330 *transition = 0;
    if (ring->last < ring->unknown1c8 && ring->unknown1c8 < ring->walked) {
        next = ring->nodes[ring->unknown1c8 & 15];
        transition = static_cast<Transition00c10330 *>(ring->values[ring->unknown1c8 & 15]);
    }
    if (current && !(ring->unknown1d4 >> (ring->last & 15) & 1)) {
        NodeList583950 *list = FUN_00c0e890(self, current);
        const unsigned at = ring->last & 15;
        ring->unknown1d4 |= 1 << at;
        ring->lists[at] = list;
    }
    if (!next || ring->unknown1d4 >> (ring->unknown1c8 & 15) & 1)
        return;
    if (transition && transition->count) {
        NodeList583950 *list = ring->last < ring->walked ? ring->lists[ring->last & 15] : 0;
        Handler583950 defaults[128] = {};
        Handler583950 *handlers = static_cast<Handler583950 *>(self->unknown128);
        if (!handlers) {
            defaults[40] = FUN_00c0a000;
            handlers = defaults;
        }
        FrameOwnerBase583950 owner(*self, list, 0);
        owner.handlers = handlers;
        owner.unknownf4 = -1.0f;
        owner.dispatchKeepingCursor(current->child58);
        FUN_00c11cf0(self, current, list);
        if (!FUN_00c0f8b0(self, transition->children, transition->count, transition->mode, 0,
                          context))
            return;
    }
    NodeList583950 *list = FUN_00c0e890(self, next);
    const unsigned entry = ring->unknown1c8;
    const unsigned at = entry & 15;
    ring->unknown1d4 |= 1 << at;
    ring->unknown180[at] = 0.0f;
    ring->lists[at] = list;
    ring->last = entry;
    if (ring->unknown1cc < entry)
        ring->unknown1cc = entry;
    self->unknown120->add(current->name);
}
