/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d2710.h"

/* derived name: the type of Object016d2710 (SwingType) */
extern Type00503fb0 *D_598a060;

/* derived name: the creator of Object016d2710 (SwingType), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x78 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0xd7c6b0) */
Object016b9108 *FUN_00d7b820(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2710));
    D_59458a4.lock();
    D_59458a8 = D_598a060;
    return new (memory) Object016d2710(name);
}
