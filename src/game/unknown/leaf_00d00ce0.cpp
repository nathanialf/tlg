/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016d20e0.h"

/* derived name: the type of Object016d20e0 (PostProcessSettings) */
extern Type00503fb0 *D_5946df8;

/* derived name: the creator of Object016d20e0 (PostProcessSettings), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x300 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xd00df7)
 * and the object constructed in place by its own constructor, out of line (0xd0ae60) */
Object016b9108 *FUN_00d00ce0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d20e0));
    D_59458a4.lock();
    D_59458a8 = D_5946df8;
    return new (memory) Object016d20e0(name);
}
