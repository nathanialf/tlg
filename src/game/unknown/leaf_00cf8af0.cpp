/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00cf8af0: 68/108 in its mini (the constructor out of line in object016d1f28.cpp, inlined by the link): the base keeps Object016b9ba0's 16-byte store at +0x9c (FLOAT_ONE and the origin's x, y, z: 0xcf8c6b) under the bounds the derived constructor stores after it, and stores those as six dwords and a qword (0xcf8c91..0xcf8ccd); this build drops the covered store and merges four of the bounds into one 16-byte store: a kept dead store. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d1f28.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5946cc8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5946cc8;

/* derived name: the creator of Object016d1f28 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place by its constructor, out of line */
Object016b9108 *FUN_00cf8af0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1f28));
    D_59458a4.lock();
    D_59458a8 = D_5946cc8;
    return new (memory) Object016d1f28(name);
}
