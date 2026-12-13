/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ba058.h"

/* the record of the type "RagdollExt" (regs.txt: 0x5947f08), left for the
 * root's constructor (`mov rax, [0x5947f08]; mov [0x59458a8], rax` at
 * 0xd15730) */
extern Type059458a8 *D_5947f08;

/* derived name: the creator of RagdollExt (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
// NONMATCHING: 69/95: the base stores +0x30 alone, then +0x34..+0x43 as one vector (0, 1, 0, 0) and +0x44
// alone (0xd15764..0xd15775); here the SLP vectorizer takes +0x30 (Object01343880's) into the vector with
// +0x34..+0x3c and +0x40 / +0x44 as a quadword. Measured (round 1850D, probe taken back): with
// Object01343880's constructor out of line in another unit (inlined by the link) the mini {this unit, that
// unit, leaf_0139e0d0} is EQUAL: in the base the derived stores were merged at the unit stage without the
// base class's, i.e. that constructor was not visible to this unit.
Object016b9108 *FUN_00d15640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba058));
    D_59458a4.lock();
    D_59458a8 = D_5947f08;
    return new (memory) Object016ba058(name);
}
