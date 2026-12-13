/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bdee0.h"

// NONMATCHING: 87/89 single (2 compiles): store merging of scale: the base
// stores scale.x alone (`mov dword [r15+0x3c], 0x3f800000`, 0xe644fa) and
// y, z as one quadword at +0x40 (0xe64502); here x, y merge at +0x3c and z
// is alone at +0x44 (with position / rotation explicit or default, the same).
// Lead: the store-merge pairs class (another form of the three ones).
/* derived name: the creator of Object016bdee0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e643c0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bdee0));
    D_59458a4.lock();
    D_59458a8 = D_5a8cef0;
    return new (memory) Object016bdee0(name);
}
