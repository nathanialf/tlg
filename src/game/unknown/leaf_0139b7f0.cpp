/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array058339c0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: slot 7 of the vtable at 0x16cffe8: under the lock of the
 * array at 0x58339c0, a reference to the object appended to it (the
 * reference raised after the lock is held, 0x139b8fd), then the children of
 * the node at +0x28 cleared at +0x21c, the object's +0x38 set to -1 and
 * the owner's +0x220 cleared, and the lock given back. Method unknown. */
// NONMATCHING: 126/131 in a mini with leaf_00b46580.cpp and func_00c14bc0.cpp (the mini's TLS access aside; 61/132 single
// unit, where FUN_00b46580 has no readonly argument and the reference is read again after the call). Left: after the call
// the base tests the count through the address the constructor made (`cmp dword [rbx], 0xdeadc0de` at 0x139b911); here
// `cmp dword [r14+8]`: the link's jump threading copies the call after GVN, so the destructor's address of the count is a
// GEP of its own, not the constructor's (round 1848S). Round 1854B: the object at +0x28 is the node
// (Object01343880::node): its children at +0x40 (count at +0x48), each child's +0x21c and the node's +0x220; not
// re-measured
void Object016cffe8::slot7()
{
    D_58339c0.lock.lock();
    FUN_00b46580(Ref00503fb0<Object016cffe8>(this));
    Object016b85e0 *owner = node;
    const unsigned count = owner->children.size();
    for (unsigned i = 0; i < count; ++i)
        owner->children.at(i)->unknown21c = 0;
    time = -1.0f;
    owner->unknown220 = 0;
    D_58339c0.lock.unlock();
}

/* Slot 8, FUN_0139ba00: under the array's lock, the reference to the object
 * that slot 7 put in taken out, the last one put in its place. */
void Object016cffe8::slot8()
{
    D_58339c0.lock.lock();
    for (unsigned i = 0; i < D_58339c0.size(); ++i) {
        if (D_58339c0.at(i).get() == this) {
            D_58339c0.removeUnordered(i);
            break;
        }
    }
    D_58339c0.lock.unlock();
}
