/* src/include/tlg_game_grid0097bb30.h: a grid of 64-byte cells
 * (game region; docs/TARGETS.md), and the class that holds it. */
#ifndef TLG_GAME_GRID0097BB30_H
#define TLG_GAME_GRID0097BB30_H

#include <stddef.h>

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a cell of the grid, 64 bytes: a float at +0x4 (compared
 * with the grid's +0x90 by FUN_00978520), whether it is open at +0x24 (a
 * cell whose int is zero stops a walk, FUN_0097bb30 and FUN_00978520) and
 * whether the fill reached it at +0x28 */
struct Cell0097bb30 { /* derived name */
    u8 unknown0[0x4];
    float unknown4; /* +0x4 */
    u8 unknown8[0x1c];
    int unknown24; /* +0x24: open */
    int visited;   /* +0x28 */
    int unknown2c; /* +0x2c: set on the fill's first cell */
    u8 unknown30[0x10];
};

/* derived names: what the reference at +0x4d8 of Object016ab5d0 reaches
 * at its +0x1b8: two rows at +0x2b0 and +0x2c0, copied by the owner's slot
 * 8 of Object016a8110 (FUN_002c4300); the rest is not traced */
struct Rows016ab5d0 { /* derived name */
    u8 unknown0[0x2b0];
    Float4A row2b0; /* +0x2b0 */
    Float4A row2c0; /* +0x2c0 */
};

/* derived names: the class registered "PACondorNeckSupport" (0x9f0 bytes, FUN_0096f230 0x9736aa) over the root: the
 * bird's neck support, reached from the "NeckSupport" field of its CondorPaVariableExt (+0x4d8). It holds the grid: the
 * array of cells at +0xc0, its width at +0xf4 and its height at +0xfc; the point a fill starts from at +0x30 (the
 * argument's, else +0x40 in state 4 or +0x50), the fill made only with 1 at +0x104. Fields named safeDistance, isClose,
 * aiStatus, isTargetVisible, isPathWalk and narrow... are the registration's; the others are derived. */
class Grid0097bb30 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    Float4A point30; /* +0x30 */
    Float4A point40; /* +0x40 */
    Float4A point50; /* +0x50 */
    u8 unknown60[0x30];
    float safeDistance; /* +0x90 */
    int isClose;        /* +0x94: set when the fill reaches nothing (FUN_00978520) */
    u8 unknown98[0x14];
    float
        neckRatio; /* +0xac: derived name: the head's command hands its two ratios on (0x112dd85) */
    float headRatio;               /* +0xb0: derived name (0x112dd8d) */
    float escapePositionBlendRate; /* +0xb4 */
    float escapeRotationBlendRate; /* +0xb8 */
    u8 unknownbc[0x4];
    Cell0097bb30 *cells; /* +0xc0 */
    u8 unknownc8[0x8];
    Float4A position; /* +0xd0: FUN_0112bcd0 takes the way to a point from it (0x112c791) */
    Float4A rotation; /* +0xe0: and turns the way back by it (0x112c939) */
    u8 unknownf0[0x4];
    int width; /* +0xf4 */
    u8 unknownf8[0x4];
    unsigned
        height; /* +0xfc: unsigned (the products with the width carry no nsw: `imul r12d, ecx` then `movsxd` at 0x97882f) */
    u8 unknown100[0x4];
    int unknown104; /* +0x104 */
    u8 unknown108[0xb0];
    Rows016ab5d0 *rows1b8; /* +0x1b8 (FUN_002c4300) */
    u8 unknown1c0[0x10];
    int aiStatus; /* +0x1d0 */
    u8 unknown1d4[0x4];
    int unknown1d8; /* +0x1d8 (0x112d6e9) */
    u8 unknown1dc[0x94];
    int isTargetVisible; /* +0x270 */
    u8 pad274[0x4];
    Object016cdd88 *baseParam; /* +0x278: set once by FUN_0112bcd0 (0x112c9b6) */
    u8 unknown280[0x88];
    Name narrowUpHillPivotSetName;   /* +0x308 */
    Name narrowDownHillPivotSetName; /* +0x30c */
    float narrowHillPitch;           /* +0x310 */
    float narrowHillCeilHeight;      /* +0x314 */
    float hillPitch;                 /* +0x318: under 0 the up hill's name is taken (0x112cb04) */
    u8 unknown31c[0x2a0];
    float adjustNeckCurrentTime; /* +0x5bc */
    u8 unknown5c0[0x4];
    float unknown5c4; /* +0x5c4 */
    u8 unknown5c8[0x2bc];
    float unknown884; /* +0x884: over 0 it stands for the time above (0x112d9d8, 0x112dac3) */
    u8 unknown888[0x88];
    int unknown910; /* +0x910 (0x112d9e2, 0x112da8e) */
    int unknown914; /* +0x914: +0x910 as it was ahead of its last change (0x10ee706) */
    u8 unknown918[0x68];
    int isPathWalk; /* +0x980 */
    u8 unknown984[0x1c];
    Name pathWalkPivotSetName; /* +0x9a0 */
    u8 unknown9a4[0x4c];

    /* derived name: an index held between two others */
    static int clamp(int value, int low, int high)
    {
        return value < low ? low : (value > high ? high : value);
    }

    /* the cell at an index clamped to the grid */
    Cell0097bb30 *cell(const int &index) /* derived name */
    {
        return &cells[clamp(index, 0, width * height - 1)];
    }

    /* the column of a cell's index (the index taken unsigned: `div`) */
    int column(unsigned index) const /* derived name */
    {
        return index % width;
    }

    /* derived name: the ratios of the bird's neck and head held up by the two blend rates while it escapes; whether they
     * were (grid0097bb30_escape.cpp) */
    int holdEscapeRatios(float &neck, float &head) const;

    /* derived name: +0x910 is clear, or was ahead of its last change: an int, 1 kept for the first and `sete; movzx` for
     * the second, then tested (0x112d9e2 to 0x112d9fd); the same two tests at 0x984f6a, 0x98537d, 0x97da58, 0x9800f3 and
     * 0x980552 */
    int isUnsteady() const
    {
        if (!unknown910)
            return 1;
        return !unknown914;
    }
};

static_assert(
    offsetof(Grid0097bb30, point30) == 0x30 && offsetof(Grid0097bb30, safeDistance) == 0x90 &&
        offsetof(Grid0097bb30, cells) == 0xc0 && offsetof(Grid0097bb30, position) == 0xd0 &&
        offsetof(Grid0097bb30, width) == 0xf4 && offsetof(Grid0097bb30, height) == 0xfc &&
        offsetof(Grid0097bb30, unknown104) == 0x104 && offsetof(Grid0097bb30, rows1b8) == 0x1b8 &&
        offsetof(Grid0097bb30, aiStatus) == 0x1d0 &&
        offsetof(Grid0097bb30, isTargetVisible) == 0x270 &&
        offsetof(Grid0097bb30, baseParam) == 0x278 &&
        offsetof(Grid0097bb30, narrowUpHillPivotSetName) == 0x308 &&
        offsetof(Grid0097bb30, hillPitch) == 0x318 && offsetof(Grid0097bb30, unknown5c4) == 0x5c4 &&
        offsetof(Grid0097bb30, isPathWalk) == 0x980 &&
        offsetof(Grid0097bb30, pathWalkPivotSetName) == 0x9a0 && sizeof(Grid0097bb30) == 0x9f0,
    "Grid0097bb30");

/* derived name: the index of the cell a point lies in (0x97b790, not
 * written) */
int FUN_0097b790(Grid0097bb30 *grid, const Float4A *point, int unknown2);

#endif
