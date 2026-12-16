/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object007ac460.h"

/* the record of the type "RagdollConstraintController" (regs.txt: 0x58188a0), left
 * for the root's constructor (`mov rax, [0x58188a0]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_58188a0;

/* derived name: the creator of RagdollConstraintController (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_007a6f20(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object007ac460));
    D_59458a4.lock();
    D_59458a8 = D_58188a0;
    return new (memory) Object007ac460(name);
}
