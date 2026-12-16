/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016c7880.h"

/* the record of RagdollNodeConstraintDirect's type (FUN_007b3320), left for
 * Object016b9108's constructor (`mov rax, [0x5818898]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_5818898;

/* derived name: the creator of RagdollNodeConstraintDirect, of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x100
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: its
 * constructor in line after RagdollNodeConstraint's (0x7a7110). */
Object016b9108 *FUN_007a6d40(void *, const Name &name)
{
    void *memory = operator new(sizeof(RagdollNodeConstraintDirect));
    D_59458a4.lock();
    D_59458a8 = D_5818898;
    return new (memory) RagdollNodeConstraintDirect(name);
}
