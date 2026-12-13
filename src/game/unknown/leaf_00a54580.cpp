/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ce3b0.h"

/* derived name: the creator of Object016ce3b0 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00a54580(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ce3b0));
    D_59458a4.lock();
    D_59458a8 = D_5827ec8;
    return new (memory) Object016ce3b0(name);
}
