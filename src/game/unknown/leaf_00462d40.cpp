/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9ae0.h"

/* derived name: the creator of Object016a9ae0 (SensorInfo), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x1e0 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax`) and the object
 * constructed in place, its constructor inlined */
Object016b9108 *FUN_00462d40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9ae0));
    D_59458a4.lock();
    D_59458a8 = D_57d5610;
    return new (memory) Object016a9ae0(name);
}
