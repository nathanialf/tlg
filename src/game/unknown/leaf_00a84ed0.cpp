/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2860.h"

/* derived name: the creator of Object016b2860 (Ai2BhvRootInstance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x38 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`) and the
 * object constructed in place, its constructor inlined */
Object016b9108 *FUN_00a84ed0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2860));
    D_59458a4.lock();
    D_59458a8 = D_5828fe0;
    return new (memory) Object016b2860(name);
}
