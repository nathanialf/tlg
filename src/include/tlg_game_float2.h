/* src/include/tlg_game_float2.h: a pair of floats (game region;
 * docs/TARGETS.md). Every name here is derived: the executable is stripped
 * and no string names them. The layout extent built from it is
 * tlg_game_cell.h's. */
#ifndef TLG_GAME_FLOAT2_H
#define TLG_GAME_FLOAT2_H

/* derived name: two floats as plain data (the element of the Vec2 curve,
 * tlg_game_object016d0300.h: aligned to 4, FUN_013a0090 reallocates the
 * curves' blocks with the alignment 4, `mov ecx, 4` at 0x13a01a9 and
 * 0x13a020b) */
struct Float2Data { /* derived name */
    float x;
    float y;
};

struct Float2 /* derived name */
{
    Float2() {}

    Float2(const Float2Data &o) : x(o.x), y(o.y) {}

    Float2(float x, float y) : x(x), y(y) {}

    /* number by number, as Float4's from Float4Data (tlg_math.h): each an
     * integer move in the unit's own optimiser (the constructor of
     * Object016b8560: the pairs joined across their ends with the name and
     * the colours beside them, 0xc2f0ee, 0xc2f108, 0xc2f0e9) */
    Float2 &operator=(const Float2Data &o)
    {
        x = o.x;
        y = o.y;
        return *this;
    }

    /* the same from another pair (the readers of a file's pairs: 0xc77518 to
     * 0xc77531, 0xc79453 to 0xc7945e) */
    Float2 &operator=(const Float2 &o)
    {
        x = o.x;
        y = o.y;
        return *this;
    }

    float x; /* +0x0 */
    float y; /* +0x4 */
};

/* derived name: the default limits of a pitch, -90 and 90 degrees, defined
 * in float4_points.cpp and initialised by the constructor there: the link
 * evaluates it and folds every copy (FUN_00623110 copies it whole to +0x7c of
 * Object016cb3b0: one 8-byte store of the two at 0x623293) */
extern const Float2 FLOAT2_LIMITS_90; /* derived name */

#endif
