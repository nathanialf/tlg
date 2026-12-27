/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_lanedistance.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_request00759270.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* a point moved by an offset given as three floats, the point's w kept: relativeTo()'s other way. x and y
 * are summed offset first and z point first, the w moved as an int, here (0x7a5b2d to 0x7a5b39, 0x7a5aea)
 * and in FUN_003aa2c0 (0x3ac58c to 0x3ac5b8), FUN_003c42d0 (0x3c4c85 to 0x3c4cae) and FUN_01061610
 * (0x1061d4d to 0x1061d7d) */
static inline Float4A movedBy(const Float4A &point, float x, float y, float z) /* derived name */
{
    return Float4A(point.x + x, point.y + y, point.z + z, point.w);
}

/* the request's point is laid on its edge's line, and the edges are walked
 * from there, the way asked for, until the reach is used up (no answer), an
 * edge's flags end the walk (2) or an edge has no neighbour at its far end
 * (1) */
void FUN_007a5aa0(const PathPoint00b0bbf0 *edges, Request00759270 *request)
{
    int index = request->index;
    int forward = request->upward;
    const PathPoint00b0bbf0 &first = edges[index];
    const Float4A offset =
        relativeTo(request->point, first.position.x, first.position.y, first.position.z);
    const float along = offset.x * first.side.x + offset.y * first.side.y + offset.z * first.side.z;
    Float4A place =
        movedBy(first.position, along * first.side.x, along * first.side.y, along * first.side.z);
    const Float4A &end = forward ? first.end : first.position;
    float distance = distanceBetweenPoints(place.x, place.y, place.z, end.x, end.y, end.z);
    int answered = 0;
    int edgeFlags = 0;
    while (distance < request->reach) {
        const PathPoint00b0bbf0 &edge = edges[index];
        const int flagged = edge.flags & request->flags;
        if (request->unknown8 ? flagged != 0 : flagged == 0) {
            answered = 2;
            edgeFlags = edge.flags;
            break;
        }
        /* the far end: the edge's own place, its address made ahead of the index compare (0x7a5bcd,
         * 0x7a5c9d), or its end where it is walked forward (0x7a5bdf, 0x7a5caf) */
        const Float4A *farEnd = &edge.position;
        if (request->index != index)
            distance += edge.length;
        const int linked = forward == 0 ? edge.hasNext : edge.hasPrevious;
        if (forward)
            farEnd = &edge.end;
        place = *farEnd;
        if (!linked) {
            answered = 1;
            break;
        }
        int neighbour;
        int neighbourForward;
        if (forward) {
            if (!edge.hasPrevious)
                break;
            neighbour = edge.previous;
            neighbourForward = edge.previousForward;
        } else {
            if (!edge.hasNext)
                break;
            neighbour = edge.next;
            neighbourForward = edge.nextForward;
        }
        if (neighbour == -1)
            break;
        index = neighbour;
        forward = neighbourForward;
    }
    request->answered = answered;
    request->endIndex = index;
    request->endUpward = forward;
    request->found = answered ? distance : FLT_MAX;
    request->place = place;
    request->unknown70 = edgeFlags;
}
