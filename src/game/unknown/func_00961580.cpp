/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00961580 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5821880(D_15cb5dd, false);
Name D_5821884(D_15cb5e6, false);
Name D_5821888(D_15c627c);
Name D_582188c(D_15c62a5);

/* derived name: TricoParticleRenderableObject's constructor (inlined in
 * FUN_00958460, 0x958695 to 0x958891) */
inline Object016c7b78::Object016c7b78(const Name &name)
    : Object016d18b0(name), unknown150(0), unknown154(0), unknown158(0), unknown15c(2),
      unknown160(2), unknown164(0), unknown1f0(0), unknown1f4(0), unknown1fc(0), unknown200(0)
{
    /* the identity: the ints' zero stores come before it (0x9587af, 0x9587ba) */
    transform1b0[0] = VECTOR_X.data();
    transform1b0[1] = VECTOR_Y.data();
    transform1b0[2] = VECTOR_Z.data();
    transform1b0[3] = VECTOR_W.data();
    flags16 |= 1;
    layer = 6;
    renderableFlags |= 0x201;
}

/* derived name: the type of Object016b0fb0 (ParticleRenderable) */
extern Type00503fb0 *D_5821220;

/* derived name: the creator of Object016b0fb0 (ParticleRenderable) */
Object016b9108 *FUN_00958460(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0fb0));
    D_59458a4.lock();
    D_59458a8 = D_5821220;
    return new (memory) Object016b0fb0(name);
}
