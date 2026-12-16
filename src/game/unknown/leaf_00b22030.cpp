/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b5530.h"

/* derived name: the type of Object016b5530 (CustomWaterModifierGroup) */
extern Type00503fb0 *D_5832e10;

/* derived name: the creator of Object016b5530 (CustomWaterModifierGroup), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x80 bytes are allocated, the creation
 * lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xb22147)
 * and the object constructed in place */
Object016b9108 *FUN_00b22030(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b5530));
    D_59458a4.lock();
    D_59458a8 = D_5832e10;
    return new (memory) Object016b5530(name);
}
