/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00d48cd0.h"

/* derived name: the creator of Object00d48cd0 (SHGrid; the creator shape:
 * the first argument is not used): its bytes allocated, the creation lock
 * taken, the type's record left for the root's constructor, and the object
 * constructed in place, its constructor inlined but the base's (0xc55320) */
Object016b85e0 *FUN_00d48af0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00d48cd0));
    D_59458a4.lock();
    D_59458a8 = D_5948d78;
    return new (memory) Object00d48cd0(name);
}
