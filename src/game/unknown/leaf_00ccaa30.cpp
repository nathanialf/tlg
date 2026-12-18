/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d18b0.h"

/* derived name: the type of Object016d18b0 (ParticleRenderExt) */
extern Type00503fb0 *D_5945a80;

/* derived name: the creator of Object016d18b0 (ParticleRenderExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x120 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xccab31)
 * and the object constructed in place: Object016ba190's constructor (0xd23490) out of line, the
 * rest inlined */
Object016b9108 *FUN_00ccaa30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d18b0));
    D_59458a4.lock();
    D_59458a8 = D_5945a80;
    return new (memory) Object016d18b0(name);
}
