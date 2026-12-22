/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8560.h"

/* derived name: the creator of Object016b8560 ("ElectricityEffectSettings"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called) */
Object016b9108 *FUN_00c2efa0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8560));
    D_59458a4.lock();
    D_59458a8 = D_5938c38;
    return new (memory) Object016b8560(name);
}
