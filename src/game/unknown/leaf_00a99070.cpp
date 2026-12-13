/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2b90.h"

/* derived name: the creator of Object016b2b90 ("Ai2InstructionEntity"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x270
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 83/88, only the order of the stores after the base's
// constructor: the base stores the two references at +0x260 first
// (`vxorps xmm0`; `vmovups [r15+0x260]` at 0xa99192), then +0x238..+0x257
// (32 bytes) and +0x258; here the 32 bytes first and the references last.
// The fields assigned in the constructor's body gave the same (refuted,
// round 1826D)
Object016b85e0 *FUN_00a99070(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2b90));
    D_59458a4.lock();
    D_59458a8 = D_5829b28;
    return new (memory) Object016b2b90(name);
}
