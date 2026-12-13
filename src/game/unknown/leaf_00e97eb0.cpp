/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016be3a8.h"

/* derived name: the creator of Object016be3a8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 108/121 in the mini (the same under D113): store order (the Texture constructor's, inlined) (class S): the base stores the xmm of
// 1, 0x57, 4, 1 at +0x4c (from 0x15488c0) between +0x5c and +0x68; here
// after +0x88. With the four values in the initialiser list instead, the
// zero xmm at +0x40 splits (82/110).
Object016b9108 *FUN_00e97eb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016be3a8));
    D_59458a4.lock();
    D_59458a8 = D_5a8dba0;
    return new (memory) Object016be3a8(name);
}
