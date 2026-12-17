/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_decalparticlespot.h"

/* DecalParticleSpot (tlg_game_decalparticlespot.h): its destructor is the
 * class's key function, so this file emits the vtable */
DecalParticleSpot::~DecalParticleSpot() {}

/* derived name: the record of the class's type (DecalParticleSpot), left for
 * the root's constructor (`mov rax, [0x58317c0]; mov [0x59458a8], rax` before
 * the constructor's call at 0xb0d5c1) */
extern Type059458a8 *D_58317c0;

/* derived name: the creator of DecalParticleSpot (the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest in line */
Object016b9108 *FUN_00b0d4c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(DecalParticleSpot));
    D_59458a4.lock();
    D_59458a8 = D_58317c0;
    return new (memory) DecalParticleSpot(name);
}
