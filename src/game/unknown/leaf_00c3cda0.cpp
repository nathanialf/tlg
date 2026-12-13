/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_task00c3e720.h"

/* derived name: the type registered as "PhysicsCharacterColliderFeedbackTask"
 * (FUN_00c3e720), left for Object016b9108's constructor (read at 0x5938d28,
 * stored to 0x59458a8) */
extern Type00503fb0 *D_5938d28;

/* derived name: the creator of the class, of FUN_002188b0's signature (the first
 * argument is not used): 0x98 bytes allocated, the creation lock taken, the
 * type's record left, the object constructed in place (the base's constructor
 * 0xd68470 called out of line, then the class's vptr stored). */
Object016b9108 *FUN_00c3cda0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d0f58));
    D_59458a4.lock();
    D_59458a8 = D_5938d28;
    return new (memory) Object016d0f58(name);
}
