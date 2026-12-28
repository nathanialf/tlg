/* src/include/tlg_game_record0020c3c0.h: what a section of a mesh keeps for each of its points
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0020C3C0_H
#define TLG_GAME_RECORD0020C3C0_H

#include "tlg_game_debugtext.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: two matrices of four 16-byte aligned rows, each row copied lane by lane, then
 * sixteen bytes in one aligned move (FUN_0020c3c0, the append of an array of them); made by
 * FUN_01343ce0 of a point and a rotation (0x133cfc7): the first is the rotation's matrix with the
 * point as its fourth row (0x1343d39 to 0x1343d59), the second its inverse (0x1343d60 to
 * 0x13442a0; made again from the first at 0x2091ab to 0x209781). The words of +0x80 are read
 * from FUN_01343ce0's stores alone (two floats at 0x1343d1c and 0x1343d24, the eight bytes of
 * +0x88 in one store at 0x1343d2c). Those eight bytes are the style of a debug text made with no
 * argument, 0x3f800000ffff0000 (0x1343cff): FUN_00315bf0 makes the same value as a local (0x316b2b,
 * stored at 0x316b35) and hands it to FUN_00205720 as its style (0x316b51 to 0x316b88) */
struct Record0020c3c0 { /* derived name */

    Record0020c3c0() {}

    /* FUN_01343ce0 (leaf_00208ba0.cpp): the record of a turned shape at a point. What the two
     * floats are is not traced. A constructor: it returns nothing (0x13442a5 to 0x13442ba leave the
     * guard in rax) and stores the style itself (0x1343d2c), which no caller does ahead of it
     * (0x207e88 to 0x207ec3, 0x133cfa6 to 0x133cfc7). Its three callers hand over the addresses of
     * both vectors (0x207e9f and 0x207ea3, 0x133cfb9 and 0x133cfc1, 0x133d7bb and 0x133d7cd) */
    Record0020c3c0(const Float4A &position, const Float4A &rotation, float x_, float y_);

    Matrix01343ce0 frame;    /* +0x0 */
    Matrix01343ce0 back;     /* +0x40 */
    float x;                 /* +0x80 */
    float y;                 /* +0x84 */
    TextStyle00205810 style; /* +0x88 */
};

#endif
