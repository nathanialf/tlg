/* src/include/tlg_game_object016b23f8.h: the class whose vtable is at
 * 0x16b23f8 (game region; docs/TARGETS.md), registered
 * "Ai2DistanceInformation". Every name here is derived but the field names
 * the type registers. */
#ifndef TLG_GAME_OBJECT016B23F8_H
#define TLG_GAME_OBJECT016B23F8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_math.h"

/* the zero vector of float4_points.cpp (derived name): the three points
 * reset() clears are copies of it (the link folds them: their zeros merge
 * after the store to +0x90, the clear of +0x24 to +0x44 before it) */
extern const Float4Data FLOAT4_ZERO;

/* derived names: the class whose vtable is at 0x16b23f8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a7b250),
 * derived from Object016b9108: its slots 2 to 4 are the base's. An object
 * counted by the references an array holds (the count at +0x8,
 * tlg_game_node.h's Ref00503fb0), made by FUN_00cbc5a0 of the type at
 * 0x5828c78 (FUN_00a82fc0): the type FUN_002370b0 registers as
 * "Ai2DistanceInformation" (FUN_00cbb0e0 at 0x246c39, the size 0xc0), whose
 * field records name the fields in quotes below (their kinds: regs.py); the
 * values at +0x40, +0x84 to +0x8c, +0x94 (the largest float after a reset),
 * +0x98 and +0xa0 have no record. */
class Object016b23f8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a7b250: every field as reset() leaves
     * it (0xa7b36f to 0xa7b3d5: the same stores in the same order) */
    Object016b23f8(const Name &name) : Object016b9108(name)
    {
        reset();
    }

    /* leaf_00a7b410.cpp, the key function: that file emits the vtable */
    virtual ~Object016b23f8();

    /* derived name: a new one under the empty name (below the class) */
    static Object016b23f8 *make();

    /* every field cleared, the one at +0x94 to the largest float
     * (FUN_00a82fc0, before each copy), the ones from +0x80 in the order
     * FUN_00a82fc0 copies them (+0x84 and +0x88 after +0x9c: the stores
     * from +0x64 merge into one 32-byte store, those to +0x84 to +0x8c stay
     * apart) */
    void reset() /* derived name */
    {
        score = 0;
        range = 0;
        distance = 0;
        average = 0;
        length = 0;
        intLength = 0;
        angle = 0;
        unknown40 = 0;
        start = FLOAT4_ZERO;
        end = FLOAT4_ZERO;
        direction = FLOAT4_ZERO;
        naviMeshRayLength = 0;
        isHit = 0;
        unknown94 = 3.40282347e+38f;
        unknown98 = 0;
        isHitNaviMesh = 0;
        unknown84 = 0;
        unknown88 = 0;
        unknowna0 = 0;
        unknown8c = 0;
        apCandidate.set(0, 0, 0, 0);
    }

    float score;             /* +0x24 */
    float range;             /* +0x28 */
    float distance;          /* +0x2c */
    float average;           /* +0x30 */
    float length;            /* +0x34 */
    int intLength;           /* +0x38 */
    float angle;             /* +0x3c */
    int unknown40;           /* +0x40 */
    Float4A start;           /* +0x50 */
    Float4A end;             /* +0x60 */
    Float4A direction;       /* +0x70 */
    float naviMeshRayLength; /* +0x80 */
    int unknown84;           /* +0x84 */
    int unknown88;           /* +0x88 */
    int unknown8c;           /* +0x8c */
    int isHit;               /* +0x90 */
    float unknown94;         /* +0x94 */
    int unknown98;           /* +0x98 */
    int isHitNaviMesh;       /* +0x9c */
    int unknowna0;           /* +0xa0 */
    Float4A apCandidate;     /* +0xb0 */
};

/* derived name: the record of the class's type (`mov rsi, [0x5828c78]` in
 * FUN_00a82fc0; left for the root's constructor by the creator
 * FUN_00a7b250) */
extern Type00503fb0 *D_5828c78;

/* FUN_00cbc5a0 of the class's type under the empty name: the name's
 * temporary ends inside, so the link (the callee's name read only) folds its
 * release even where an append follows the call before the end of the
 * caller's statement (FUN_00a7d7e0: `mov dword [rbp-0x50], 0; lea rdx,
 * [rbp-0x50]` and no release after the append at 0xa7e025; cookbook 4240) */
inline Object016b23f8 *Object016b23f8::make()
{
    return static_cast<Object016b23f8 *>(FUN_00cbc5a0(D_5945a38, D_5828c78, Name(), 0));
}

/* the typed layer's append over these objects (tlg_game_array01343a80.h),
 * compiled once, in the constructor's unit (FUN_00a83630, leaf_00a7d7e0.cpp:
 * the body is FUN_00a18d00's byte for byte), and called from 14 sites in 5 functions
 * (FUN_00a7c0c0, FUN_00a7cc90, FUN_00a7d7e0, FUN_00a7eaa0, FUN_00a82fc0) */
extern template void RefArray0134f620<Object016b23f8>::push(const Ref00503fb0<Object016b23f8> &);

#endif
