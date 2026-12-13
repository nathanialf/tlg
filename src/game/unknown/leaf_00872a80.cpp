/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00875120.h"

/* derived name: the creator of Object00875120 ("GuideSystemTask"), of
 * FUN_002188b0's signature (the first argument is not used): 0x1b8 bytes
 * allocated, the creation lock taken, the type's record left, the object
 * constructed in place (the base's constructor 0xd68470 called out of line,
 * the rest inlined). */
Object016b9108 *FUN_00872a80(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00875120));
    D_59458a4.lock();
    D_59458a8 = D_581e3a0;
    return new (memory) Object00875120(name);
}
