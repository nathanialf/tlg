/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2298.h"

/* derived name: the type of Object016b2298 (SpellSystemTask) */
extern Type00503fb0 *D_5827ed8;

/* derived name: the creator of Object016b2298 (SpellSystemTask), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x48eb8 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0xa5d530) */
Object016b9108 *FUN_00a54870(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2298));
    D_59458a4.lock();
    D_59458a8 = D_5827ed8;
    return new (memory) Object016b2298(name);
}
