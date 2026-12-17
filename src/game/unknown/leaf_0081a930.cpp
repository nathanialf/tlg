/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object the holder's array refers to (its last
 * reference destroys it through slot 2, `call [rax+0x10]` at 0x81aa95; its
 * callers hand their own `this`: FUN_00818e60, slot 7 of the vtable at
 * 0x16ae7e0, FUN_00b1b910, of 0x16b4dc0, both with slot 2 the root's
 * release 0xcb66f0).
 * The array is the typed layer over the references (tlg_game_array01343a80.h);
 * its append over this class, FUN_00751ca0, is the layer's push() over it,
 * placed right after this user (the base's calls 0x81aa3a and 0x81aaa1
 * here, 0x751397 in FUN_00742080, 0x75d44d in FUN_0075d2f0 and 0x81a883,
 * 0x81a8eb in FUN_0081a530 are its only references) */
class Counted00751ca0 : public Object016b9108
{ /* derived name */
};

struct Object0081a930 { /* derived name */
    u8 unknown0[0x10];
    RefArray0134f620<Counted00751ca0> array10; /* +0x10 */
};

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x24], r14d` at 0x81a961, the creation lock's wait), the reference, held
 * for the call, appended, the lock given back. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 415 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_0081a930(Object0081a930 *holder, Counted00751ca0 *object)
{
    holder->array10.lock.lock();
    holder->array10.push(Ref00503fb0<Object016b9108>(object));
    holder->array10.lock.unlock();
}
