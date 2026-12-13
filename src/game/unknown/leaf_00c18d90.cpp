/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b7f00.h"

/* derived name: the creator of Object016b7f00 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 87/89 (the same under D113): store order (class S): the base stores the second
// name (+0x30) before the quadword of the flags and the first name (+0x28,
// 0xc18eb2 / 0xc18eba); here in the members' order.
Object016b9108 *FUN_00c18d90(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b7f00));
    D_59458a4.lock();
    D_59458a8 = D_5937b90;
    return new (memory) Object016b7f00(name);
}
