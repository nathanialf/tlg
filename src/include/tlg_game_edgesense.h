/* src/include/tlg_game_edgesense.h: which way along an edge of a path a body faces. */
#ifndef TLG_GAME_EDGESENSE_H
#define TLG_GAME_EDGESENSE_H
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_math.h"

/* derived name: whether the edge's end lies no further back than its start for a body turned by
 * `rotation`: both ends turned by the opposite rotation and their third lanes compared. In line in
 * FUN_0079b9f0 (0x79bc2f to 0x79bd23) and FUN_00797d40 (the compare at 0x79834e to 0x79835c), where
 * the turned start has the place in the frame that the record made behind it takes over */
inline bool leadsAhead(const PathPoint00b0bbf0 &edge, const Float4A &rotation)
{
    const Float4A start =
        turnedPoint(edge.position, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Float4A end =
        turnedPoint(edge.end, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    return end.z >= start.z;
}
#endif
