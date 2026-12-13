/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array058339c0.h"

/* derived names: the object at +0x28 of Object016cffe8, as far as slot 7
 * reads it: an array of the items at +0x40 (its count at +0x48, 0x139b981)
 * and the word at +0x220 */
struct Item0139b7f0 { /* derived name */
    u8 unknown0[0x21c];
    int unknown21c; /* +0x21c */
};

struct Owner0139b7f0 { /* derived name */
    u8 unknown0[0x40];
    Array05943280<Item0139b7f0 *> items40; /* +0x40 */
    u8 unknown58[0x1c8];
    int unknown220; /* +0x220 */
};

/* derived names: slot 7 of the vtable at 0x16cffe8: under the lock of the
 * array at 0x58339c0, a reference to the object appended to it (the
 * reference raised after the lock is held, 0x139b8fd), then the items of
 * the object at +0x28 cleared at +0x21c, the object's +0x38 set to -1 and
 * the owner's +0x220 cleared, and the lock given back. Method unknown. */
// NONMATCHING: 126/131 in a mini with leaf_00b46580.cpp and func_00c14bc0.cpp (the mini's TLS access aside; 61/132 single
// unit, where FUN_00b46580 has no readonly argument and the reference is read again after the call). Left: after the call
// the base tests the count through the address the constructor made (`cmp dword [rbx], 0xdeadc0de` at 0x139b911); here
// `cmp dword [r14+8]`: the link's jump threading copies the call after GVN, so the destructor's address of the count is a
// GEP of its own, not the constructor's (round 1848S). Round 1868S: on main's model (Object016cffe8 over Object01343880,
// whose +0x28 is a void pointer: the static_cast from it is a draft's, the owner's class not settled; +0x38 the registered
// time): not re-measured
void Object016cffe8::slot7()
{
    D_58339c0.lock.lock();
    FUN_00b46580(Ref00503fb0<Object016cffe8>(this));
    Owner0139b7f0 *owner = static_cast<Owner0139b7f0 *>(unknown28);
    const unsigned count = owner->items40.size();
    for (unsigned i = 0; i < count; ++i)
        owner->items40.at(i)->unknown21c = 0;
    time = -1.0f;
    owner->unknown220 = 0;
    D_58339c0.lock.unlock();
}
