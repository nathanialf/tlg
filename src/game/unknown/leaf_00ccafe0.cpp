/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_rigidbodyext.h"

/* the record of the type "CharacterProxyExt" (regs.txt: 0x5945c00), left for the root's
 * constructor (`mov rax, [0x5945c00]; mov [0x59458a8], rax` at 0xccb0d0) */
extern Type059458a8 *D_5945c00;

/* derived name: the creator of CharacterProxyExt (the creator shape: the first argument
 * is not used): its bytes allocated, the creation lock taken, the type's
 * record left, and the object constructed in place, the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00ccafe0(void *, const Name &name)
{
    void *memory = operator new(sizeof(CharacterProxyExt));
    D_59458a4.lock();
    D_59458a8 = D_5945c00;
    return new (memory) CharacterProxyExt(name);
}
