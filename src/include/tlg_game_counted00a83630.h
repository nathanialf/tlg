/* src/include/tlg_game_counted00a83630.h: the objects the arrays FUN_00a83630
 * appends to hold (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_COUNTED00A83630_H
#define TLG_GAME_COUNTED00A83630_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0), made by FUN_00cbc5a0 of the
 * type at 0x5828c78 (FUN_00a82fc0): the type FUN_002370b0 registers as
 * "Ai2DistanceInformation" (FUN_00cbb0e0 at 0x246c39, the size 0xc0), whose
 * field records name the fields in quotes below (their kinds: regs.py); the
 * values at +0x40, +0x84 to +0x8c, +0x94 (the largest float after a reset),
 * +0x98 and +0xa0 have no record. */
struct Counted00a83630 : Object016b9108 { /* derived name */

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
        start.set(0, 0, 0, 0);
        end.set(0, 0, 0, 0);
        direction.set(0, 0, 0, 0);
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

/* the array's append (leaf_00a83630.cpp) */
void FUN_00a83630(Array05943280<Ref00503fb0<Counted00a83630>> *array,
                  const Ref00503fb0<Counted00a83630> &value); /* derived name */

#endif
