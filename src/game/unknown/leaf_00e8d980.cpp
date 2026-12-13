/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5a8d5a0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5a8d5a0;

// NONMATCHING: 66/91 single and in its mini (1 compile): here the position and
// the rotation are one 32-byte store and the falloff pairs with the sensor's
// ratio; the base stores the three vectors as three 16-byte `vmovups` (the
// first two from one register, 0xe8dab8, 0xe8dabe) and pairs the ratio with
// the radius (0xe8dad2). Lead: vectors stored whole and unaligned (a 16-byte
// value type of 4-byte alignment), not tried.
/* derived name: the creator of Object016d2f80 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e8d980(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2f80));
    D_59458a4.lock();
    D_59458a8 = D_5a8d5a0;
    return new (memory) Object016d2f80(name);
}
