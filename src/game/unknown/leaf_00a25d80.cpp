/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object016b1c18.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00a25fe0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b1c18::~Object016b1c18() {}

/* derived name: the type of Object016b1c18 (SaveData) */
extern Type00503fb0 *D_58270e0;

/* derived name: the creator of Object016b1c18 (SaveData), of
 * FUN_002188b0's signature (the first argument is not used): the object's
 * 0x68 bytes are allocated (`mov edi, 0x68` at 0xa1cff8), the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8],
 * rax` at 0xa1d0e1) and the object constructed in place. FUN_00a1d2d0 passes
 * its address to the type registry. */
// NONMATCHING: 81/175, 736 bytes for 733: the three allocations' joins (cookbook 17663's class). The link's GVN
// load PRE makes the next heap `phi [reload, null]` at each join (the arm with no heap forwarded from the store
// and the tested value's equality propagated), the later passes thread the join on it (store and test copied
// into the malloc arm, &block40 and &unknown48 kept in r12/r13); the base keeps one join (0xa1d17a, 0xa1d1d4)
// reached from the malloc arms with the table's register (rbx), the fallbacks placed at the end (0xa1d284..).
// Everything else (lock, type, base constructor, stores, clears, 0xd0000009) is the base's order.
Object016b9108 *FUN_00a1cfe0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1c18));
    D_59458a4.lock();
    D_59458a8 = D_58270e0;
    return new (memory) Object016b1c18(name);
}
