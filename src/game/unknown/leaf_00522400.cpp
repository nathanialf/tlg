/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_makeunit.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_request00912740.h"
#include "tlg_libc.h"
#include "tlg_math.h"

// NONMATCHING: 1411 bytes for 1427, 242 of 267 instructions in the base's order, 57 equal (round 2896F, in
// a mini). Left: the search's two answers joined without a jump (0x52274d to 0x52275f), the direction's w
// kept in a slot (0x52253d; here in a register), the order of the new point's lanes (0x522684 to
// 0x5226b1), Interval read as a float ahead of the new point's zeroing (0x52282e in front of 0x52284e, as a
// constructor's argument is) and the registers behind them
/* derived names: a path carried on past its tail along an arc of its
 * TurnRadius until it has turned by `angle` degrees: a point each Interval,
 * the step's angle the chord's (twice the arc sine of half the interval over
 * the radius), the last point's direction turned by it about the vertical.
 * Each step is asked for on the navigation mesh first. 1 when the whole turn
 * was made, 0 where the mesh says no or the radius is nothing */
int FUN_00522400(Object016ab1d8 *path, float angle)
{
    if (path->TurnRadius <= 0.00001f)
        return 0;
    const float sign = angle >= 0.0f ? 1.0f : -1.0f;
    const float ratio = path->Interval * 0.5f / path->TurnRadius;
    const float step =
        asinf(ratio < -1.0f ? -1.0f : (ratio < 1.0f ? ratio : 1.0f)) * 2.0f * 57.295776f * sign;
    const float wanted = fabsf(angle);
    const float stride = fabsf(step);
    for (float turned = 0.0f; turned <= wanted; turned += stride) {
        const Float4Data position = path->tail288->point;
        Float4A direction(path->tail288->direction30);
        direction.y = 0.0f;
        makeUnitLength(direction);
        const float cosine = cosf(step * 0.017453292f);
        const float sine = sinf(step * 0.017453292f);
        Float4A ahead(direction);
        ahead.x = direction.x * cosine + direction.z * sine;
        ahead.z = direction.z * cosine - direction.x * sine;
        const Float4A next(position.x + ahead.x * path->Interval,
                           position.y + ahead.y * path->Interval,
                           position.z + ahead.z * path->Interval, position.w);
        Object016c7368 line(position, next);
        FUN_00912740(static_cast<Mesh00912740 *>(path->Navmesh.get()), &line);
        bool off = false;
        if (path->unknown3f0)
            off = !line.unknown90 || !line.unknown70;
        if (off || line.found)
            return 0;
        path->tail288->direction30 = ahead;
        path->tail288->length10 = path->Interval;
        PathPoint0051b980 *tail = path->tail288;
        tail->step14 = sqrtf(tail->direction30.x * tail->direction30.x +
                             tail->direction30.z * tail->direction30.z) *
                       tail->length10;
        PathPoint0051b980 *point = new PathPoint0051b980;
        point->length10 = path->Interval;
        static_cast<Float4A &>(point->point) = next;
        point->direction30 = ahead;
        point->step14 = sqrtf(ahead.x * ahead.x + ahead.z * ahead.z) * point->length10;
        path->appendPoint(point);
        path->FrontRest += path->Interval;
    }
    return 1;
}
