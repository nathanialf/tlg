/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6d70.h"

/* derived name: the creator of Object016b6d70 ("PhysicsWindProbe"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called) */
Object016b9108 *FUN_00b7d020(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6d70));
    D_59458a4.lock();
    D_59458a8 = D_5835c28;
    return new (memory) Object016b6d70(name);
}
