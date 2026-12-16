/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b81d0.h"

/* derived name: the creator of Object016b81d0 (BhvSwitchInstance), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x40 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`) and the
 * object constructed in place, its constructor inlined */
Object016b9108 *FUN_00c1ce60(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b81d0));
    D_59458a4.lock();
    D_59458a8 = D_59381b8;
    return new (memory) Object016b81d0(name);
}
