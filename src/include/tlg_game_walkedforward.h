#ifndef TLG_GAME_WALKEDFORWARD_H
#define TLG_GAME_WALKEDFORWARD_H

#include "tlg_game_matrix01343890.h"
#include "tlg_game_path00b0bbf0.h"

/* derived name: whether a walk at the signed speed along the edge goes toward the edge's far end,
 * by which end has the greater third lane in the frame, each end carried through the frame turned
 * back; 0 where the speed is 0. The base has this run at three sites: 0x776e5c to 0x777205 in
 * FUN_00776bd0, and FUN_00791820's two, behind the matrices made at 0x791ee3 and 0x79231c, which
 * share the end from 0x792678 to 0x7926bd. The frame is turned back for each end: the size of its
 * determinant is tested twice (0x776fd0, 0x7770d0) and each arm has its own scale (0x777099,
 * 0x777157). The matrix is the caller's: FUN_00791820's two stand in arms of which one runs, and
 * have cells of their own (rbp-0xb0 and rbp-0x70) */
inline int walkedForward(const Matrix01343890 &frame, const PathPoint00b0bbf0 &edge, float speed)
{
    const float start = carried(edge.position, inverted(frame)).z;
    const float end = carried(edge.end, inverted(frame)).z;
    int along = 0;
    if (speed > 0.0f)
        along = end >= start;
    else if (speed < 0.0f)
        along = end <= start;
    return along;
}

#endif
