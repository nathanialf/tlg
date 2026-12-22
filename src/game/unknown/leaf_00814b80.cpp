/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ae630.h"

/* derived name: the record of ElectricityEffectManager's type, left for the
 * root's constructor (`mov rax, [0x581b1f8]; mov [0x59458a8], rax` at
 * 0x814c70) */
extern Type059458a8 *D_581b1f8;

/* derived name: the creator of Object016ae630 (ElectricityEffectManager;
 * the creator shape: the first argument is not used): its 0x310 bytes
 * allocated, the creation lock taken, the type's record left, and the
 * object constructed in place: Object016b85e0's constructor (0xc55320) out
 * of line, the rest inlined */
Object016b85e0 *FUN_00814b80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae630));
    D_59458a4.lock();
    D_59458a8 = D_581b1f8;
    return new (memory) Object016ae630(name);
}
