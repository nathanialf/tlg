/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_skyboxsettings.h"

/* the record of the type "SkyBoxSettings" (regs.txt: 0x5949070), left for
 * the root's constructor (`mov rax, [0x5949070]; mov [0x59458a8], rax` at
 * 0xd52250) */
extern Type059458a8 *D_5949070;

// NONMATCHING: 83/142 in a mini with leaf_0139e0d0, leaf_00cb65f0, leaf_0020c3b0 and leaf_013439c0
// (742 bytes for 748, round 1902C under Float4A's subscript constructor; 88/142 and 739 bytes in round
// 1882C, the first difference now fogColor's `movabs` placed after the vptr's lea): the base stores sunLightDirection and +0xc0 as two aligned 16-byte
// vectors from the pool (0x1545fb0, 0x1545fa0) and +0xac alone, where the build's lanes merge across
// the fields (16 bytes at +0xac and +0xbc); after the calls the base's order is the source's (the
// first six stores equal), but its vector chunks (16 bytes at +0xd4, +0xf0, one ymm at +0x138) are
// cut where the build's are not: the unit-stage SLP groups this object's stores in program order and
// the build has six stores more before the calls (the two vectors as lanes). Lead: the two vectors
// copied from vectors the unit does not see as constants (VECTOR_W; +0xc0 a file's static Vector4,
// folded at the link); the constructor must stay inline for the creator to take it (a third compile
// with it defined out of line beside the creator kept the call)
/* derived name: the creator of SkyBoxSettings (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00d52160(void *, const Name &name)
{
    void *memory = operator new(sizeof(SkyBoxSettings));
    D_59458a4.lock();
    D_59458a8 = D_5949070;
    return new (memory) SkyBoxSettings(name);
}
