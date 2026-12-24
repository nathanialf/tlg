/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_particleswingset.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58331f0]; mov [0x59458a8], rax` before the
 * constructor's call, 0xb3dcf0) */
extern Type059458a8 *D_58331f0;

/* derived name: the creator of TricoParticleSwingSetNormal, FUN_00953850's shape: the
 * object's 0x70 bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined (Object016cf1c0's vptrs and
 * members, then the class's own vptrs, 0xb3dd0d..0xb3ddb0) */
Object016b9108 *FUN_00b3dc00(void *, const Name &name)
{
    void *memory = operator new(sizeof(TricoParticleSwingSetNormal));
    D_59458a4.lock();
    D_59458a8 = D_58331f0;
    return new (memory) TricoParticleSwingSetNormal(name);
}
