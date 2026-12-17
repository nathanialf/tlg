/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an object the holder's array refers to (its last
 * reference destroys it through slot 2, `call [rax+0x10]` at 0x1331e85; its
 * caller FUN_001b4d50 hands the object the registry's creator FUN_00cbc5a0
 * makes, 0x1b4da4).
 * The array is the typed layer over the references (tlg_game_array01343a80.h);
 * its append over this class, FUN_001b59d0, is the layer's push() over it,
 * placed right after this user (the base's calls 0x1331e2a and 0x1331e91
 * here and 0x1b54bb, 0x1b554e in FUN_001b51c0 are its only references) */
class Counted001b59d0 : public Object016b9108
{ /* derived name */
};

struct Object01331d20 { /* derived name */
    u8 unknown0[0x38];
    RefArray0134f620<Counted001b59d0> array38; /* +0x38 */
};

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x4c], r14d` at 0x1331d51, the creation lock's wait), the reference, held
 * for the call, appended, the lock given back. */
void FUN_01331d20(Object01331d20 *holder, Counted001b59d0 *object)
{
    holder->array38.lock.lock();
    holder->array38.push(Ref00503fb0<Object016b9108>(object));
    holder->array38.lock.unlock();
}
