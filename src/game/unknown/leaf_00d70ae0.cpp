/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object0139d760.h"

/* derived name: the creator of Object016bab08 ("WindRecvExt"; the creator
 * shape: the first argument is not used): its bytes allocated, the creation
 * lock taken, the type's record left, and the object constructed in place,
 * its constructor in line (the root's 0xcb6310 called) */
Object016b9108 *FUN_00d70ae0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bab08));
    D_59458a4.lock();
    D_59458a8 = D_598a008;
    return new (memory) Object016bab08(name);
}
