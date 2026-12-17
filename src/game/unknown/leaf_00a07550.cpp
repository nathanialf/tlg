/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object the holder's array refers to (its last
 * reference destroys it through slot 2, `call [rax+0x10]` at 0xa076b5; its
 * one caller FUN_00b47aa0 hands its own `this`, slot 7 of the vtable at
 * 0x16b61b0, whose slot 2 is the root's release 0xcb66f0).
 * The array is the typed layer over the references (tlg_game_array01343a80.h);
 * its append over this class, FUN_00a07850, is the layer's push() over it,
 * placed right after this user (the base's calls 0xa0765a and 0xa076c1
 * here and 0x133fdc6 in FUN_0133fcb0 are its only references) */
class Counted00a07850 : public Object016b9108
{ /* derived name */
};

struct Object00a07550 { /* derived name */
    u8 unknown0[0x28];
    RefArray0134f620<Counted00a07850> array28; /* +0x28 */
};

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x3c], r14d` at 0xa07581, the creation lock's wait), the reference, held
 * for the call, appended, the lock given back. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 415 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00a07550(Object00a07550 *holder, Counted00a07850 *object)
{
    holder->array28.lock.lock();
    holder->array28.push(Ref00503fb0<Object016b9108>(object));
    holder->array28.lock.unlock();
}
