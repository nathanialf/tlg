/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_heading.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8e30.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived names: what is asked about the walls beside the way, made on the frame of both callers (0x39abd9,
 * 0x3d5ac3): the side, the reach, the path the condor is on where the caller has one, and the step answered */
struct WallGaze003d5ba0 {
    int side; /* +0x0: 0 for the walls at +0x3560 */
    u8 unknown4[0x4];
    float unknown8; /* +0x8: above zero, only the steps about the stretch at +0x218 are looked at */
    u8 unknownc[0x4];
    float distance;             /* +0x10: a wall nearer than this counts */
    const Object016ab1d8 *path; /* +0x18 */
    int index;                  /* +0x20: the step found, -1 for none */
};

/* FUN_003d5ba0: whether the walls beside the way leave the condor its gaze. 0 and the step where a wall is
 * nearer than asked, or where the condor would look 30 degrees or more off the normal of a wall on the side
 * of what it is interested in; that wall is kept at +0x35f0 and +0x3600. Else 1 */
// NONMATCHING: 117 of 267 instructions, 1164 of 1147 bytes. The base holds the answer in eax and spills it
// (0x3d5c3c, 0x3d5cb4), this keeps it in r15; the interest is in r14 there (0x3d5ca3), here on the stack.
int Object016a8e30::FUN_003d5ba0(Object016a8430 *condor, WallGaze003d5ba0 *query) /* derived name */
{
    unknown35e0 = 0;
    if (!(dbgFlags & 0x100))
        return 1;
    const Array01343a80<WallInflSpace003d6020> &walls = query->side == 0 ? values3560 : values3578;
    int first = 0;
    int last = walls.size();
    if (query->unknown8 > 0.0f) {
        const int low = (int)((unknown218 - cutFrontLen) / wallInflSmplIntv);
        const int high = (int)((cutFrontLen + unknown218) / wallInflSmplIntv);
        first = low >= 0 ? low : 0;
        last = high <= last ? high : last;
    }
    int isFree = 1;
    for (int i = first; i < last; ++i) {
        const WallInflSpace003d6020 &wall = walls.at(i);
        if (wall.unknown78 == 2 && wall.sides) {
            const float nearest =
                wall.distances[0] < wall.distances[1] ? wall.distances[0] : wall.distances[1];
            if (isFree && nearest < query->distance) {
                isFree = 0;
                query->index = i;
            }
        }
    }
    const Object00aabe40 *interest =
        static_cast<const Links00aabe40 *>(condor->interestSystem.get())->unknown28.get();
    if (!interest)
        return isFree;
    const Object016ab1d8 *path = query->path;
    if (!path)
        path = Ref00503fb0<Object016ab1d8>(condor->part560).get();
    const Object016ab1d8 *next = Ref00503fb0<Object016ab1d8>(condor->part568).get();
    const float x = next->BasePos.x - path->BasePos.x;
    const float z = next->BasePos.z - path->BasePos.z;
    const int size = walls.size();
    const int start = (int)((sqrtf(x * x + z * z) + totalFrontLen) / wallInflSmplIntv);
    const int end = start + 10 <= size ? start + 10 : size;
    for (int i = start; i < end; ++i) {
        const WallInflSpace003d6020 &wall = walls.at(i);
        if (!wall.sides)
            continue;
        const Float4A toGaze(interest->pos.x - wall.position.x, 0.0f,
                             interest->pos.z - wall.position.z, interest->pos.w);
        const Float4A direction = levelDirection(toGaze);
        const int side = wall.normal.z * toGaze.x - wall.normal.x * toGaze.z < 0.0f ? 1 : 0;
        if (!wall.isOnSide(side))
            continue;
        if (degreesBetweenXYZ(direction, wall.normal) >= 30.0f) {
            if (query->index == -1 || i < query->index)
                query->index = i;
            unknown35e0 = 1;
            wallToGaze = toGaze;
            gazeWallPosition = wall.position;
            return 0;
        }
    }
    return isFree;
}
