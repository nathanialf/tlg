/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01367690.h"
#include "tlg_game_request00759270.h"
#include "tlg_math.h"

/* derived names: FUN_00758e20 with the same arguments, then the edge at
 * `index` walked from twice, once up and once down (the way from the edge's
 * own rise), each answer stored in the target. The first request ends before
 * the second is made: its array is freed at 0x7593ef to 0x759428, and the
 * second stands in the same place of the frame (0x75947e) */
void Object01367690::FUN_00759270(Member01367690 *target, int index, const PathPoint00b0bbf0 *ends,
                                  const Float4A &a, const Float4A &b, const Float4A &c,
                                  const Float4A &d)
{
    FUN_00758e20(target, index, ends, a, b, c, d);
    const PathPoint00b0bbf0 &edge = edges[index];
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y >= edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[4] = request.found;
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = edge.end.y < edge.position.y;
        request.point = target->unknown0;
        request.flags = id;
        request.reach = reach;
        FUN_007a5aa0(edges, &request);
        target->unknown64[5] = request.found;
    }
}
