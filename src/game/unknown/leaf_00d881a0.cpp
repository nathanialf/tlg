/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d27b8.h"

/* the record of the type "SwingCommonParam" (regs.txt: 0x598a628), left for
 * the root's constructor (`mov rax, [0x598a628]; mov [0x59458a8], rax` at
 * 0xd88290) */
extern Type059458a8 *D_598a628;

/* derived name: the creator of SwingCommonParam (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00d881a0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d27b8));
    D_59458a4.lock();
    D_59458a8 = D_598a628;
    return new (memory) Object016d27b8(name);
}
