/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_rigidbodyext.h"

/* the record of the type "CharacterBodyExt" (regs.txt: 0x5a8d750), left for the root's
 * constructor (`mov rax, [0x5a8d750]; mov [0x59458a8], rax` at 0xe8ee80) */
extern Type059458a8 *D_5a8d750;

/* derived name: the creator of CharacterBodyExt (the creator shape: the first argument
 * is not used): its bytes allocated, the creation lock taken, the type's
 * record left, and the object constructed in place, the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e8ed90(void *, const Name &name)
{
    void *memory = operator new(sizeof(CharacterBodyExt));
    D_59458a4.lock();
    D_59458a8 = D_5a8d750;
    return new (memory) CharacterBodyExt(name);
}
