/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b78e50: 75/113 in its mini (with float4_points, leaf_00b7cab0, leaf_00847290): the four (0, 1, 0, 0) vectors copied from the unit's VECTOR_Y now merge with the ints before them, from +0x14c and +0x18c as the base's (0xb78fb0, 0xb78ff0), but as one 32-byte store each where the base makes two 16-byte ones (+0x14c, +0x15c; +0x18c then dwords), and +0x1ac..+0x1cc one 32-byte store where the base has a 16-byte zero at +0x1a8 and a 16-byte store at +0x1b8: the merge width of these integer-typed runs (store merging class). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6d10.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5835a20]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5835a20;

/* derived name: the creator of Object016b6d10 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place (the base WaterSampler's constructor out of line, the rest inline) */
Object016b9108 *FUN_00b78e50(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6d10));
    D_59458a4.lock();
    D_59458a8 = D_5835a20;
    return new (memory) Object016b6d10(name);
}
