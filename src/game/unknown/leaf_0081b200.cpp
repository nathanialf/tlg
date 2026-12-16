/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ae900.h"

/* derived name: the creator of Object016ae900 (CustomRenderExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's block is taken from RenderExt's pool
 * (FUN_00d1fb50, as FUN_00d1fe60 takes it), the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x81b307)
 * and the object constructed in place: Object016ba190's constructor (0xd23490) out of line,
 * then the vptr */
Object016b9108 *FUN_0081b200(void *, const Name &name)
{
    void *memory = FUN_00d1fb50();
    D_59458a4.lock();
    D_59458a8 = D_581b798;
    return new (memory) Object016ae900(name);
}
