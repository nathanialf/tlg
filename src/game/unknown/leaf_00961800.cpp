/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b1308.h"

/* derived name: the type of Object016b1308 (TricoParticleParameterTable) */
extern Type00503fb0 *D_58218a0;

/* derived name: the creator of Object016b1308 (TricoParticleParameterTable), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0xb0 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0x961901) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00961800(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1308));
    D_59458a4.lock();
    D_59458a8 = D_58218a0;
    return new (memory) Object016b1308(name);
}
