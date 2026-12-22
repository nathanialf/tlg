/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_tricowind.h"

/* derived name: the type of ParticleWindObjectInformation */
extern Type00503fb0 *D_58207b8;

/* derived name: the creator of ParticleWindObjectInformation, of
 * FUN_002188b0's signature (the first argument is not used): the object's 0x40 bytes are
 * allocated, the creation lock taken, the type left for Object016b9108's constructor (`mov
 * [0x59458a8], rax` at 0x923e71) and the object constructed in place: Object016b9108's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00923d70(void *, const Name &name)
{
    void *memory = operator new(sizeof(ParticleWindObjectInformation));
    D_59458a4.lock();
    D_59458a8 = D_58207b8;
    return new (memory) ParticleWindObjectInformation(name);
}

/* derived name: the type of TricoWindNormal */
extern Type00503fb0 *D_58207c0;

/* derived name: the creator of TricoWindNormal, as FUN_00923d70 (the type
 * stored at 0x923ff1) */
Object016b9108 *FUN_00923ef0(void *, const Name &name)
{
    void *memory = operator new(sizeof(TricoWindNormal));
    D_59458a4.lock();
    D_59458a8 = D_58207c0;
    return new (memory) TricoWindNormal(name);
}
