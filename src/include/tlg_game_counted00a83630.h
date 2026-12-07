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
 * type at 0x5828c78 (FUN_00a82fc0): ints from +0x24 to +0x40, three points
 * from +0x50, more values from +0x80 to +0xa0 (the largest float at +0x94
 * after a reset) and a point at +0xb0. */
struct Counted00a83630 : Object016b9108 { /* derived name */

    /* every field cleared, the one at +0x94 to the largest float
     * (FUN_00a82fc0, before each copy), the ones from +0x80 in the order
     * FUN_00a82fc0 copies them (+0x84 and +0x88 after +0x9c: the stores
     * from +0x64 merge into one 32-byte store, those to +0x84 to +0x8c stay
     * apart) */
    void reset() /* derived name */
    {
        unknown24 = 0;
        unknown28 = 0;
        unknown2c = 0;
        unknown30 = 0;
        unknown34 = 0;
        unknown38 = 0;
        unknown3c = 0;
        unknown40 = 0;
        unknown50.set(0, 0, 0, 0);
        unknown60.set(0, 0, 0, 0);
        unknown70.set(0, 0, 0, 0);
        unknown80 = 0;
        unknown90 = 0;
        unknown94 = 3.40282347e+38f;
        unknown98 = 0;
        unknown9c = 0;
        unknown84 = 0;
        unknown88 = 0;
        unknowna0 = 0;
        unknown8c = 0;
        unknownb0.set(0, 0, 0, 0);
    }

    int unknown24;     /* +0x24 */
    int unknown28;     /* +0x28 */
    int unknown2c;     /* +0x2c */
    int unknown30;     /* +0x30 */
    int unknown34;     /* +0x34 */
    int unknown38;     /* +0x38 */
    int unknown3c;     /* +0x3c */
    int unknown40;     /* +0x40 */
    Float4A unknown50; /* +0x50 */
    Float4A unknown60; /* +0x60 */
    Float4A unknown70; /* +0x70 */
    int unknown80;     /* +0x80 */
    int unknown84;     /* +0x84 */
    int unknown88;     /* +0x88 */
    int unknown8c;     /* +0x8c */
    int unknown90;     /* +0x90 */
    float unknown94;   /* +0x94 */
    int unknown98;     /* +0x98 */
    int unknown9c;     /* +0x9c */
    int unknowna0;     /* +0xa0 */
    Float4A unknownb0; /* +0xb0 */
};

/* the array's append (leaf_00a83630.cpp) */
void FUN_00a83630(Array05943280<Ref00503fb0<Counted00a83630>> *array,
                  const Ref00503fb0<Counted00a83630> &value); /* derived name */

#endif
