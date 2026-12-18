/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6dc8.h"

/* derived name: the record of the type "PseudoHinge", left for the root's
 * constructor before the constructor's call; made by its registration
 * (leaf_00b81ca0.cpp) */
extern Type059458a8 *D_5835c58;

/* derived name: the default creator of Object016b6ee8 ("PseudoHinge", the creator shape: the
 * first argument is not used): its bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00b81ae0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6ee8));
    D_59458a4.lock();
    D_59458a8 = D_5835c58;
    return new (memory) Object016b6ee8(name);
}
