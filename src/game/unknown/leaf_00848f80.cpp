/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aeff0.h"

/* derived name: the creator of Object016aeff0 ("EnvironmentManager"), of
 * FUN_002188b0's signature (the first argument is not used): 0x110 bytes
 * allocated, the creation lock taken, the type's record left, the object
 * constructed in place (the base's constructor 0xd68470 called out of line,
 * the rest inlined). */
Object016b9108 *FUN_00848f80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aeff0));
    D_59458a4.lock();
    D_59458a8 = D_581d028;
    return new (memory) Object016aeff0(name);
}
