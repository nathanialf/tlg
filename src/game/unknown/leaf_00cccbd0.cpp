/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_constraint.h"

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x5945c20]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5945c20;

/* derived name: the creator of ConstraintTargetExt (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00cccbd0(void *, const Name &name)
{
    void *memory = operator new(sizeof(ConstraintTargetExt));
    D_59458a4.lock();
    D_59458a8 = D_5945c20;
    return new (memory) ConstraintTargetExt(name);
}
