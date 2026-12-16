/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8db8.h"

/* derived name: the type of Object016b9048 ("WaterTarget", regs FUN_00ca4420 0xca72eb: 0x60
 * bytes) */
extern Type00503fb0 *D_5945858;

/* derived name: the creator of Object016b9048 (WaterTarget), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x60 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xcb3271) and the
 * object constructed in place: ModifierTarget's base-object constructor out of line (0xca3e70,
 * whose row names the complete one: one body), the rest inlined */
Object016b9108 *FUN_00cb3170(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b9048));
    D_59458a4.lock();
    D_59458a8 = D_5945858;
    return new (memory) Object016b9048(name);
}
