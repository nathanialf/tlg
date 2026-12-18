/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2b90.h"

/* derived name: the creator of Object016b2b90 ("Ai2InstructionEntity"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x270
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. The angle is FLOAT_ZERO's copy (constructor), so the references'
 * zero (one memset at stage 1) is stored before +0x238..+0x25b (one memset
 * of the link, 0xa99192..0xa991a8). */
Object016b85e0 *FUN_00a99070(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2b90));
    D_59458a4.lock();
    D_59458a8 = D_5829b28;
    return new (memory) Object016b2b90(name);
}
