/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_009b64b0: 149/271 in a mini with leaf_0139e0d0.cpp, leaf_00cb65f0.cpp and float4_points.cpp (round 1878F): ofsPos and ofsRot copied from D_5822b10 in the member list put the copies where the base has them (0x9b67b0, after +0xd8, before +0x100), but as two 16-byte loads and xmm stores (the implicit copy, cookbook 2182), where the base loads two quadwords once and stores eight dwords (a by-value pass split member by member; set() in the body gave that split but after every initialiser, 143/271). The merge groups from +0x100 differ as before (base +0x100 32; +0x120..+0x12c dwords; +0x178 32; +0x1a0 16). Lead: a by-value copy in member order (the same shape at 9a5af0's five records). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cde08.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5822430]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5822430;

/* derived name: the creator of Object016cde08, of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x1d0 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the class's own inlined after it. */
Object016b9108 *FUN_009b64b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016cde08));
    D_59458a4.lock();
    D_59458a8 = D_5822430;
    return new (memory) Object016cde08(name);
}
