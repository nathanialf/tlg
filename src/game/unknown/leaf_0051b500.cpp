/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived name: the same by the points' steps (+0x14), the offset scaled to
 * the point's length; 0 and an offset of 0 when the points end first */
static PathPoint0051b980 *pointAtStep(Object016ab1d8 *path, float distance, float &offset)
{
    PathPoint0051b980 *point = path->unknown270;
    offset = 0.0f;
    if (!point)
        return 0;
    float along = distance + path->unknown278;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->step14)) {
                offset = along / point->step14 * point->length10;
                return point;
            }
            along -= point->step14;
        }
        return 0;
    }
    along = -along;
    for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
         point = static_cast<PathPoint0051b980 *>(point->previous8)) {
        if (!(along > point->step14)) {
            offset = (1.0f - along / point->step14) * point->length10;
            return point;
        }
        along -= point->step14;
    }
    return 0;
}

/* derived name: the path's debug draw while bit 0 of DebugDraw is set: the
 * poses at its rests behind and ahead (FUN_0051e210), the poses every 2
 * along its length ahead, by lengths and by steps, then its points from the
 * head and from the current one. The drawing itself (in `colour`, with
 * `flags`) is compiled out of this build: the poses are still made and the
 * points still walked (the poses are the draw's, unused here). */
// NONMATCHING: 242 of 245 aligned in the path's mini, 1147 bytes as the base: every block, call, walk, frame slot
// and register is the base's (the closing walks load their first point before the loop, 0x51b7f1 and 0x51b808, the
// links are typed as the node). Left: (1) DebugDraw read whole (0x51b526 `mov eax, [r12+0x2ac]; test al, 1`), here
// its byte tested in memory; (2) FrontRest loaded before the current point behind the first pose (0x51b590), here
// behind it.
void FUN_0051b500(Object016ab1d8 *path, u32 colour, u32 flags)
{
    if (!(path->DebugDraw & 1))
        return;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(-path->BackRest, offset);
    const PathPoint0051b980 behind = FUN_0051e210(path, point, offset, -path->BackRest >= 0.0f);
    point = path->pointAtLength(path->FrontRest, offset);
    const PathPoint0051b980 ahead = FUN_0051e210(path, point, offset, path->FrontRest >= 0.0f);
    for (float distance = 2.0f; distance <= path->FrontLen; distance += 2.0f) {
        point = path->pointAtLength(distance, offset);
        const PathPoint0051b980 byLength = FUN_0051e210(path, point, offset, distance >= 0.0f);
        point = pointAtStep(path, distance, offset);
        const PathPoint0051b980 byStep = FUN_0051e210(path, point, offset, distance >= 0.0f);
    }
    for (PathPoint0051b980 *each = path->head280; each;
         each = static_cast<PathPoint0051b980 *>(each->next0)) {
        /* each point drawn (compiled out) */
    }
    for (PathPoint0051b980 *each = path->unknown270; each;
         each = static_cast<PathPoint0051b980 *>(each->next0)) {
        /* each point from the current one drawn (compiled out) */
    }
}
