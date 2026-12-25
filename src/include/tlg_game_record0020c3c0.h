/* src/include/tlg_game_record0020c3c0.h: what a section of a mesh keeps for each of its points
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0020C3C0_H
#define TLG_GAME_RECORD0020C3C0_H

#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived name: eight bytes made as one value, 0x3f800000ffff0000: three functions make it as a
 * local of their own (0x316b2b stored at 0x316b35, 0x35669c stored at 0x3566a6, 0x84af6b stored
 * at 0x84af83 and handed by its address to a virtual function, 0x84af78), and FUN_01343ce0
 * stores it whole into the record (0x1343cff, 0x1343d2c). INFERRED two 16-bit words and a float
 * set by a default constructor: what they mean is not traced */
struct Words00316b2b { /* derived name */

    Words00316b2b() : unknown0(0), unknown2(0xffff), unknown4(1.0f) {}

    unsigned short unknown0; /* +0x0 */
    unsigned short unknown2; /* +0x2 */
    float unknown4;          /* +0x4 */
};

/* derived names: two matrices of four 16-byte aligned rows, each row copied lane by lane, then
 * sixteen bytes in one aligned move (FUN_0020c3c0, the append of an array of them); made by
 * FUN_01343ce0 of a point and a rotation (0x133cfc7): the first is the rotation's matrix with the
 * point as its fourth row (0x1343d39 to 0x1343d59), the second its inverse (0x1343d60 to
 * 0x13442a0; made again from the first at 0x2091ab to 0x209781). The words of +0x80 are read
 * from FUN_01343ce0's stores alone (two floats at 0x1343d1c and 0x1343d24, the eight bytes of
 * +0x88 in one store at 0x1343d2c) */
struct Record0020c3c0 {      /* derived name */
    Matrix01343ce0 frame;    /* +0x0 */
    Matrix01343ce0 back;     /* +0x40 */
    float x;                 /* +0x80 */
    float y;                 /* +0x84 */
    Words00316b2b unknown88; /* +0x88 */
};

/* the record of a turned shape at a point; not written. What the two floats are is not traced. Its
 * three callers hand over the addresses of both (0x207e9f and 0x207ea3, 0x133cfb9 and 0x133cfc1,
 * 0x133d7bb and 0x133d7cd) */
void FUN_01343ce0(Record0020c3c0 *record, const Float4A &position, const Float4A &rotation, float x,
                  float y); /* derived name */

#endif
