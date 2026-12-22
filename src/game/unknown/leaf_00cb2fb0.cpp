/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8fd0.h"

/* derived name: the creator of Object016b8fd0 (WaterModifier), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0xc0 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xcb30b1)
 * and the object constructed in place: the base's constructor (0xca34c0) out of line, the
 * rest inlined */
Object016b9108 *FUN_00cb2fb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8fd0));
    D_59458a4.lock();
    D_59458a8 = D_5945850;
    return new (memory) Object016b8fd0(name);
}
