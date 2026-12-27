/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_object00774560.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_request00759270.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* the request's point is laid on its edge's line, and the edges are walked
 * from there, the way asked for, until the reach is used up (no answer), an
 * edge's flags end the walk (2) or an edge has no neighbour at its far end
 * (1) */
// NONMATCHING: 745 of 749 bytes, 155 of 186 instructions alike with registers masked (a mini, round
// 2676S). Left: in both loops the edge has its address made ahead of the index compare in the base
// (0x7a5bcd, 0x7a5c9d), behind it here; the choice of the flag of the link is `cmove` there (0x7a5c07),
// `cmovne` here; r12 is not used here; the point has its x in xmm1 at the entry there (0x7a5aab), in xmm0 here
void FUN_007a5aa0(const PathPoint00b0bbf0 *edges, Request00759270 *request)
{
    int index = request->index;
    int forward = request->upward;
    const PathPoint00b0bbf0 &first = edges[index];
    const float offsetX = request->point.x - first.position.x;
    const float offsetY = request->point.y - first.position.y;
    const float offsetZ = request->point.z - first.position.z;
    const float along = first.side.x * offsetX + first.side.y * offsetY + first.side.z * offsetZ;
    Float4A place(first.position +
                  Vector0077bac0(along * first.side.x, along * first.side.y, along * first.side.z));
    const Float4A &end = forward ? first.end : first.position;
    const float dx = place.x - end.x;
    const float dy = place.y - end.y;
    const float dz = place.z - end.z;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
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
        if (index != request->index)
            distance += edge.length;
        place = forward ? edge.end : edge.position;
        if (!(forward ? edge.hasPrevious : edge.hasNext)) {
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
