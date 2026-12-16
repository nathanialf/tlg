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
 * constructor (0xcb6310) out of line, the rest inlined; EntityExt's
 * constructor (leaf_00c5a000.cpp) is inlined only by the link, so +0x30 is
 * stored alone before the vector of +0x34..+0x43 (0xd15764..0xd15775) */
Object016b9108 *FUN_00d15640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba058));
    D_59458a4.lock();
    D_59458a8 = D_5947f08;
    return new (memory) Object016ba058(name);
}
