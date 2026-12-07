/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived name: the default handler of kind 40 (0xc0a000, a handler of the
 * tables FUN_00525530 fills; leaf_00c10330.cpp) */
int FUN_00c0a000(Owner583950 *self, void *node);

/* derived name: the last entry of a ring walked again: an owner built from
 * the walker over the entry's list (the builder's where the ring has none),
 * with the walker's handlers at +0x128 or a table of the default handler of
 * kind 40 alone, hands the entry's node at +0x58 to the handler of its kind
 * (the same owner as FUN_00c10330's; called by FUN_005897a0) */
// NONMATCHING: 32/101, 497/501 bytes in a mini with frame_owner583950.cpp (1 compile, round 1443D);
// the frame, the copy and the dispatch are the base's; left: (1) FUN_00c0a000's address is a GOT load
// here, a `lea` in the base: it has no body in the tree (1526 bytes); (2) the base selects the owner's
// handlers with a `cmove` from the builder's +0x48 when the chosen table is null (0xc111a9), as
// FUN_00c10330's: the constructor takes the table, the builder's where null (a merge over its five units)
void FUN_00c11110(FrameOwnerBase583950 *self, WalkRing583950 *ring)
{
    Node583950 *current = 0;
    NodeList583950 *list = 0;
    if (ring->last < ring->walked) {
        current = ring->nodes[ring->last & 15];
        list = ring->lists[ring->last & 15];
    }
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
}
