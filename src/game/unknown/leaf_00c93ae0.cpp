/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b8b70.h"

/* derived name: the type of Object016b8b70 (MaterialDefinition) */
extern Type00503fb0 *D_593ab28;

/* derived name: the creator of Object016b8b70 (MaterialDefinition), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x1f0 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0xc9ac00) */
Object016b9108 *FUN_00c93ae0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b8b70));
    D_59458a4.lock();
    D_59458a8 = D_593ab28;
    return new (memory) Object016b8b70(name);
}
