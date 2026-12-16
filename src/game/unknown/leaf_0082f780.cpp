/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object0082f900.h"

/* derived name: the type of Object0082f900 (TimerExt, regs FUN_001bd010
 * 0x1c02fd: 0x48 bytes, parent EntityExt) */
extern Type00503fb0 *D_581c720;

/* derived name: the creator of Object0082f900 (TimerExt), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x48 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x82f881) and the
 * object constructed in place: Object016b9108's constructor (0xcb6310) out of line, EntityExt's
 * and TimerExt's in line (0x82f89b to 0x82f8c6) */
Object016b9108 *FUN_0082f780(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object0082f900));
    D_59458a4.lock();
    D_59458a8 = D_581c720;
    return new (memory) Object0082f900(name);
}
