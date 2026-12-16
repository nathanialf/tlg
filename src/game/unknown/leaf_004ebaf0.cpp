/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016aa7d8.h"

/* derived name: the type of Object016aa7d8 (FishAi2Ext) */
extern Type00503fb0 *D_57d9690;

/* derived name: the creator of Object016aa7d8 (FishAi2Ext), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x390 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0x4ee410) */
Object016b9108 *FUN_004ebaf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016aa7d8));
    D_59458a4.lock();
    D_59458a8 = D_57d9690;
    return new (memory) Object016aa7d8(name);
}
