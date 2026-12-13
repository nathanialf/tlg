/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ae108.h"

/* derived name: the creator of Object016ae108 (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined (the slots' constructor out of line) */
Object016b9108 *FUN_007f4020(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae108));
    D_59458a4.lock();
    D_59458a8 = D_58199e8;
    return new (memory) Object016ae108(name);
}
