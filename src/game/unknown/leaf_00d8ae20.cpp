/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bae90.h"

/* derived name: the creator of Object016bae90 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place by its constructor, out of line */
Object016b85e0 *FUN_00d8ae20(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bae90));
    D_59458a4.lock();
    D_59458a8 = D_598a9f0;
    return new (memory) Object016bae90(name);
}
