/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_rigidbodyext.h"

/* the record of the type "OverlapSensorExt" (regs.txt: 0x5945fa0), left for the root's
 * constructor (`mov rax, [0x5945fa0]; mov [0x59458a8], rax` at 0xcd7580) */
extern Type059458a8 *D_5945fa0;

/* derived name: the creator of OverlapSensorExt (the creator shape: the first argument
 * is not used): its bytes allocated, the creation lock taken, the type's
 * record left, and the object constructed in place, the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00cd7490(void *, const Name &name)
{
    void *memory = operator new(sizeof(OverlapSensorExt));
    D_59458a4.lock();
    D_59458a8 = D_5945fa0;
    return new (memory) OverlapSensorExt(name);
}
