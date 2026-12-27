/* src/include/tlg_game_pointthrough.h: a point taken through a matrix (game
 * region; docs/TARGETS.md), moved out of leaf_00208ba0.cpp and
 * leaf_00c57c10.cpp, which each held it. */
#ifndef TLG_GAME_POINTTHROUGH_H
#define TLG_GAME_POINTTHROUGH_H

#include "tlg_game_matrix01343890.h"
#include "tlg_math.h"

/* a point through a matrix, its last lane one (0x133c108 to 0x133c1f7, 0x133c2b7 to
 * 0x133c37a) */
inline Float4A pointThrough(const Matrix01343890 &matrix, const Float4A &point) /* derived name */
{
    const Float4A *m = matrix.rows;
    return Float4A(point.x * m[0].x + point.y * m[1].x + point.z * m[2].x + m[3].x,
                   point.x * m[0].y + point.y * m[1].y + point.z * m[2].y + m[3].y,
                   point.x * m[0].z + point.y * m[1].z + point.z * m[2].z + m[3].z, 1.0f);
}

#endif
