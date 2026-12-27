/* src/include/tlg_game_transformpoint.h: a point taken through a matrix (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRANSFORMPOINT_H
#define TLG_GAME_TRANSFORMPOINT_H

#include "tlg_game_matrix01343890.h"
#include "tlg_math.h"

/* derived name: a point put through a matrix, w 1: the force fields' and the wind's pushes take a
 * point given in a node's space through the node's matrix (func_00a104a0.cpp), FUN_007540e0 and
 * FUN_007563b0 see an edge's two ends from a rotation and a point */
inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

#endif
