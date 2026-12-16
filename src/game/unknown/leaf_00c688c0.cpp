/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d15b0.h"

/* the record of the type "InstanceBuffer2" (regs.txt: 0x593a188), left for
 * the root's constructor (`mov rax, [0x593a188]; mov [0x59458a8], rax` at
 * 0xc689b0) */
extern Type059458a8 *D_593a188;

/* derived name: the creator of InstanceBuffer2 (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock
 * taken, the type's record left, and the object constructed in place, the
 * root's constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00c688c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d15b0));
    D_59458a4.lock();
    D_59458a8 = D_593a188;
    return new (memory) Object016d15b0(name);
}
