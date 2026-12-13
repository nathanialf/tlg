/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b6440.h"

/* derived name: the creator of Object016b6440 ("GrassSourceEntity"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x260
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 65/86 single-file (the TLS lines are the single-file form;
// leaf_0139e0d0 in a mini gives the base's): the base clears +0x238 to +0x258
// with two sixteen-byte integer stores (`vpxor`; `vmovdqu` at 0xb4a75f and
// 0xb4a76b), here one 32-byte float store (`vxorps ymm`); the integer
// domain of the base's spill pair at 0xb4a6b0 follows from it. Lead: the
// base's form is a memset of 0x18 bytes from +0x238 (v4i32 + i64) and the
// reference's own i64 merged with the tail; a value-initialised u8[0x18]
// there gave the same 32-byte store (refuted, round 1826D)
Object016b85e0 *FUN_00b4a640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b6440));
    D_59458a4.lock();
    D_59458a8 = D_5833ba0;
    return new (memory) Object016b6440(name);
}
