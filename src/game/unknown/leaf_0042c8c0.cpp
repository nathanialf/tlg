/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016c7d08.h"

/* derived name: the constructor (FUN_0042c8c0, called by the constructors
 * of the classes over it; FUN_0042c640 inlines it): the fields from the
 * list (the three arrays each read the thread's heap for their owner's
 * index), the object put in the world's list, then slot 9 tail-called */
Object016a9990::Object016a9990(const Name &name)
    : Pair0042c8c0(name), charaType(0), pos(0.0f, 0.0f, 0.0f, 0.0f),
      lastPos(0.0f, 0.0f, 0.0f, 0.0f), dirXZ(FLOAT4_Z), lastDirXZ(FLOAT4_Z), suspend(0),
      unknown94(0), unknown98(0), blockc8(0), blockd0(0)
{
    FUN_00228490(D_57c9390->world38, this);
    reset();
}

/* derived name: the record of the class's type ("SimpleAi2Ext"), left for
 * the root's constructor (`mov rax, [0x57d49c0]; mov [0x59458a8], rax`
 * before the constructor's call) */
extern Type059458a8 *D_57d49c0;

/* derived name: the creator of Object016a9990 (the creator shape: the first
 * argument is not used): its 0x110 bytes allocated, the creation lock taken,
 * the type's record left, and the object constructed in place: its
 * constructor (0x42c8c0, above) inlined, the root's (0xcb6310) and
 * FUN_00228490 calls, slot 9 called through the vtable last */
// NONMATCHING: 124/137 in the mini {this, leaf_00c5a000, leaf_0139e0d0, leaf_00cb65f0,
// float4_points} (633 B against 622; the constructor above stays equal there): the constructor is
// inlined here as in the base, but dirXZ and lastDirXZ (two FLOAT4_Z copies) and the dwords at
// +0x90..+0x98 come out as one 16-byte constant stored twice (aligned) and three dwords, where the
// base (0x42c788 to 0x42c7a7) stores +0x70 as a qword 0, +0x78 one 16-byte (1.0, 0, 0, 0), +0x88
// 1.0 and +0x8c one 16-byte zero, as the constructor alone does: in the creator the object is new
// memory (no alias with FLOAT4_Z), so the unit stage pairs the copy's loads and stores into vectors
// before the link folds FLOAT4_Z; in the constructor alone the copy stays scalar until the fold.
// The base's creator from 0x42c74d is the constructor's own sequence (0x42c8cf..0x42c92c), 1.0 built
// as an integer (`mov ecx, 0x3f800000; vmovd xmm1, ecx`): the copies were integer constants before
// the unit's vectoriser, i.e. FLOAT4_Z's value known to this unit. Written as float literals
// (0, 0, 1, 0) the creator is the base's but that one constant (`vmovss` from the pool) and the
// constructor loses its row the same way (round 1880C). The link would not inline it here: cost 325
// against 262 (opt -std-link-opts -inline-threshold=175 over both units' stage 1).
Object016b9108 *FUN_0042c640(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a9990));
    D_59458a4.lock();
    D_59458a8 = D_57d49c0;
    return new (memory) Object016a9990(name);
}
