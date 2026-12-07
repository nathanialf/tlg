/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: the list a node is walked over, made when it is entered
 * (leaf_00c10330.cpp); FUN_005839e0's copy of a node's state byte and value
 * from the owner's first list to its second (leaf_00c03ee0.cpp) */
NodeList583950 *FUN_00c0e890(FrameOwnerBase583950 *self, Node583950 *node);
int FUN_00c03ee0(SecondCursorOwner583950 *self, Node583950 *node);

/* derived names: a handler whose address FUN_00aec5d0 takes (lea at
 * 0xaec6da): a node found in the owner's first list and in its second list
 * has its state byte and its ring copied into the second, all but the
 * ring's lists; when the ring has entries not walked, each entry's list is
 * made for it and the entry replayed by an owner like this one over the
 * entry's list with that list as the second (FUN_00c03ee0), and the copy's
 * lists are those made. Returns 0. Handler unknown. */
// NONMATCHING: 1143/1202 bytes in a mini with frame_owner583950.cpp and leaf_00c03ee0.cpp (3 compiles):
// the ring copy (three array memcpys, then the scalars), the frame layout (the arrays, the 0x1a0-byte
// owner at -0x350) and the owner's stores are the base's; left: (1) the second list's search keeps an
// i-1 induction variable in the base (`mov edi, -1; lea eax, [rdi+1]`, `cmp edi, -1` for the index's
// test), i here; (2) the count's zero test is folded to `cmp end, first` here, `test r8d, r8d` in the
// base (InstCombine's eq-of-sub fold wants a single use), and the two replay loops index by a 64-bit
// counter here where the base walks pointers with a down-counter spilled at -0x354.
int FUN_00aeffb0(FrameOwner583950 *self, Node583950 *node) /* derived name */
{
    NodeList583950 *const second = self->secondList;
    if (!second)
        return 0;
    if (self->cursor.select(node)) {
        const WalkRing583950 *from = reinterpret_cast<WalkRing583950 *>(self->cursor.value());
        NodeCursor583950 to(second);
        if (to.select(node)) {
            second->states[to.current] = self->cursor.list->states[self->cursor.current];
            WalkRing583950 *ring = reinterpret_cast<WalkRing583950 *>(to.value());
            memcpy(ring->nodes, from->nodes, sizeof(ring->nodes));
            memcpy(ring->values, from->values, sizeof(ring->values));
            memcpy(ring->unknown180, from->unknown180, sizeof(ring->unknown180));
            ring->first = from->first;
            ring->last = from->last;
            ring->unknown1c8 = from->unknown1c8;
            ring->unknown1cc = from->unknown1cc;
            ring->walked = from->walked;
            ring->unknown1d4 = from->unknown1d4;
            Node583950 *nodes[16];
            NodeList583950 *lists[16];
            NodeList583950 *seconds[16];
            if (from->walked != from->last) {
                const unsigned first = from->first;
                const unsigned end = from->last + 1;
                const unsigned count = end - first;
                unsigned taken = 0;
                for (unsigned i = first; i < end; ++i)
                    nodes[taken++] = from->nodes[i & 15];
                taken = 0;
                for (unsigned i = first; i < end; ++i)
                    lists[taken++] = from->lists[i & 15];
                for (unsigned i = 0; i < count; ++i)
                    seconds[i] = FUN_00c0e890(self, nodes[i]);
                for (unsigned i = 0; i < count; ++i) {
                    SecondCursorOwner583950 owner(*self, lists[i], seconds[i]);
                    FUN_00c03ee0(&owner, nodes[i]);
                }
            }
            unsigned taken = 0;
            for (unsigned i = ring->first; i < ring->last + 1; ++i)
                ring->lists[i & 15] = seconds[taken++];
        }
    }
    /* the second list is the owner's own again after the replay */
    self->secondList = second;
    return 0;
}
