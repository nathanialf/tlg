/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ae4d0.h"

/* derived names: the complete destructor of DistanceSwitchExt's class (tlg_game_object016ae4d0.h),
 * its own body empty, so the base destructor (0x82f900, TimerExt's) runs as a tail call; slot 0
 * of the vtable at 0x16ae4d0 (stored by FUN_00811b30), slot 1 (0x811cf0) the deleting
 * destructor calling 0x82f900 before operator delete. */
Object016ae4d0::~Object016ae4d0() {}

/* derived name: the type of Object016ae4d0 (DistanceSwitchExt) */
extern Type00503fb0 *D_581b058;

/* derived name: the creator of Object016ae4d0 (DistanceSwitchExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x70 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x811c31)
 * and the object constructed in place: Object016b9108's constructor (0xcb6310) out of line,
 * the rest inlined */
Object016b9108 *FUN_00811b30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae4d0));
    D_59458a4.lock();
    D_59458a8 = D_581b058;
    return new (memory) Object016ae4d0(name);
}
