/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: the type of Object016ccff8 (ParticleTextureInformation) */
extern Type00503fb0 *D_5821a00;

/* derived name: the creator of Object016ccff8 (ParticleTextureInformation), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x58 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0x969c41) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00969b40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ccff8));
    D_59458a4.lock();
    D_59458a8 = D_5821a00;
    return new (memory) Object016ccff8(name);
}
