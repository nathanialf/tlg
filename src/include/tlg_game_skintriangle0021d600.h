#ifndef TLG_GAME_SKINTRIANGLE0021D600_H
#define TLG_GAME_SKINTRIANGLE0021D600_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* derived names: a vertex's bones and their weights, eight of them */
struct SkinWeights8 {
    int bones[8];
    float weights[8];
};

/* derived names: a triangle of a skinned mesh: its corners' bones and
 * weights and the bones' names; FUN_00786cb0 and FUN_007d7f90 hold one, both
 * made cleared and wide (0x78a5b2 to 0x78a608, 0x7d81d1 to 0x7d8224) */
struct SkinTriangle0021d600 {
    SkinTriangle0021d600()
    {
        memset(corners, 0, sizeof(corners));
        isWide = 1;
    }

    int isWide;              /* +0x0: eight weights a corner, else four */
    SkinWeights8 corners[3]; /* +0x4 */
    Name names[3][8];        /* +0xc4 */
};

/* the bones, weights and bone names of a skinned mesh's triangle; 0 where the
 * component is no SkinMesh or has no cluster (leaf_0021d600.cpp) */
int FUN_0021d600(SkinTriangle0021d600 *triangle, const Object016b9108 *component,
                 int index); /* derived name */

#endif
