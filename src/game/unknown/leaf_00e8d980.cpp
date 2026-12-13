/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5a8d5a0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5a8d5a0;

// NONMATCHING: 71/91 single and in its mini (re-measured under D113, stock
// 3.7.1 merging): the falloff alone and the sensor's ratio / radius one
// quadword now as the base (0xe8dad2). Left: here the position and the
// rotation (0, 0, 0, 1 each) are one 32-byte store; the base stores them as
// two 16-byte `vmovups` from one register (0xe8dab8, 0xe8dabe), the size a
// third. Lead: the two are separate merge runs in the base (stock merging
// stops at a store of another memory type): the position copied from
// FLOAT4_POINT_ORIGIN (integer stores, tlg_math.h), the rotation as floats;
// not tried (the class is in tlg_game_object016b9108_inline.h: rule 4 over
// its rowed includers).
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
