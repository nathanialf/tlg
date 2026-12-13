/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8450.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5938700]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5938700;

/* derived name: the creator of Object016b8450 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 95/96 (the same under D113): the size: the base allocates 0xa0 ("Decal", regs
// FUN_00e10cd0 0xe27dc7) while the class is 0x98 here; a tail pad moves the
// derived classes' fields (they start at +0x94: leaf_00b0c790, leaf_007d9130),
// and a Float4A colour at +0x80 gives 0xa0 but a vmovaps where the base's
// FUN_00b0c790 has vmovups (0xb0c8f4): the 16-byte alignment comes from
// something the stores do not see
Object016b9108 *FUN_00c296e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8450));
    D_59458a4.lock();
    D_59458a8 = D_5938700;
    return new (memory) Object016b8450(name);
}
