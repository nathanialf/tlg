/* src/include/tlg_game_float2.h: a pair of floats (game region;
 * docs/TARGETS.md). Every name here is derived: the executable is stripped
 * and no string names them. The layout extent built from it is
 * tlg_game_cell.h's. */
#ifndef TLG_GAME_FLOAT2_H
#define TLG_GAME_FLOAT2_H

struct Float2 /* derived name */
{
    Float2() {}

    Float2(float x, float y) : x(x), y(y) {}

    float x; /* +0x0 */
    float y; /* +0x4 */
};

/* derived name: the default limits of a pitch, -90 and 90 degrees, defined
 * in float4_points.cpp and initialised by the constructor there: the link
 * evaluates it and folds every copy (FUN_00623110 copies it whole to +0x7c of
 * Object016cb3b0: one 8-byte store of the two at 0x623293) */
extern const Float2 FLOAT2_LIMITS_90; /* derived name */

#endif
