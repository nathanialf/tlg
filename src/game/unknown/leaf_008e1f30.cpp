/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object008e20b0.h"

/* derived name: the creator of Object008e20b0 ("MissionCommands_Break"), of
 * FUN_002188b0's signature (the first argument is not used): 0x98 bytes
 * allocated, the creation lock taken, the type's record left, the object
 * constructed in place (the base's constructor 0xd68470 called out of line,
 * then the class's vptr stored). */
Object016b9108 *FUN_008e1f30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object008e20b0));
    D_59458a4.lock();
    D_59458a8 = D_581f4c8;
    return new (memory) Object008e20b0(name);
}
