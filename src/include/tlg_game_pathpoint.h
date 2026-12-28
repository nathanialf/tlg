/* src/include/tlg_game_pathpoint.h: a 0x80-byte point of a path the debug
 * views draw (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PATHPOINT_H
#define TLG_GAME_PATHPOINT_H

#include "tlg_game_object016ab1d8.h"
#include "tlg_types.h"

/* derived names: a point of a path with its free width on each side: the
 * point at +0x0, the two widths at +0x10 and +0x14 (FUN_003df2d0 draws their
 * sum there), and the two edge points at +0x20 and +0x30 (FUN_003deb20 draws
 * each width at its own edge). The vectors have an assignment of their own,
 * as a path's point: FUN_003ded50 copies a point in runs around them
 * (0x3df04a to 0x3df099: +0x0, the pair at +0x10, +0x20, +0x30, the pair at
 * +0x40, +0x50, +0x60 and the word at +0x70, never the padding). The rest is
 * not traced. */
struct PathPoint /* derived name */
{
    PathVector0051e210 position;  /* +0x0 */
    float leftWidth;              /* +0x10 */
    float rightWidth;             /* +0x14 */
    PathVector0051e210 leftEdge;  /* +0x20 */
    PathVector0051e210 rightEdge; /* +0x30 */
    int unknown40;                /* +0x40 */
    int unknown44;                /* +0x44 */
    PathVector0051e210 unknown50; /* +0x50 */
    PathVector0051e210 unknown60; /* +0x60 */
    int unknown70;                /* +0x70 */
};

static_assert(sizeof(PathPoint) == 0x80, "PathPoint");

#endif
