/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b04c8.h"

/* derived name: the creator of Object016b04c8 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the constructor of
 * Object016aed28, 0x83dcb0, called out of line, the rest inlined */
Object016aed28 *FUN_008ee780(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b04c8));
    D_59458a4.lock();
    D_59458a8 = D_581f8d8;
    return new (memory) Object016b04c8(name);
}
