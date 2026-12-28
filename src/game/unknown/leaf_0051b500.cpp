/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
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

/* derived name: the path drawn in `colour` with `flags` while bit 0 of
 * `draws` is set: the poses at its rests behind and ahead (FUN_0051e210),
 * the poses every 2 along its length ahead, by lengths and by steps, then
 * its points from the head and from the current one. The draws are empty in
 * this build (tlg_game_debug_draw.h): the poses are still made, as the
 * draws' arguments, and the points still walked. The path's word is read
 * before this body begins (0x51b526, the whole word: the poses' frame slots
 * begin their life between the read and the test), so it is a parameter */
static inline void debugDrawPath(Object016ab1d8 *path, u32 draws, u32 colour, u32 flags)
{
    if (!(draws & 1))
        return;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(-path->BackRest, offset);
    debugDrawVector(FUN_0051e210(path, point, offset, -path->BackRest >= 0.0f).point, colour,
                    flags);
    const float rest = path->FrontRest;
    point = path->pointAtLength(rest, offset);
    debugDrawVector(FUN_0051e210(path, point, offset, rest >= 0.0f).point, colour, flags);
    for (float distance = 2.0f; distance <= path->FrontLen; distance += 2.0f) {
        point = path->pointAtLength(distance, offset);
        debugDrawVector(FUN_0051e210(path, point, offset, distance >= 0.0f).point, colour, flags);
        point = pointAtStep(path, distance, offset);
        debugDrawVector(FUN_0051e210(path, point, offset, distance >= 0.0f).point, colour, flags);
    }
    for (const PathPoint0051b980 *each = path->head280; each;
         each = static_cast<const PathPoint0051b980 *>(each->next0))
        debugDrawVector(each->point, colour, flags);
    for (const PathPoint0051b980 *each = path->unknown270; each;
         each = static_cast<const PathPoint0051b980 *>(each->next0))
        debugDrawVector(each->point, colour, flags);
}

/* the path drawn by its own DebugDraw. The colour and the flags go to the
 * draws: FUN_0051afa0 still loads both for its call (0x51b35c: 0xff00ffff,
 * 0x51b361: 0xfff433ff), which the link drops for arguments nothing reads
 * (docs/DECISIONS-2.md D110) */
void FUN_0051b500(Object016ab1d8 *path, u32 colour, u32 flags) /* derived name */
{
    debugDrawPath(path, path->DebugDraw, colour, flags);
}

/* derived name; its note stands at the declaration */
PathPoint0051b980 *Object016ab1d8::pointAtLength(float distance, float &offset)
{
    PathPoint0051b980 *point = unknown270;
    offset = 0.0f;
    if (!point)
        return 0;
    float along = distance + unknown278;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
        offset = along + tail288->length10;
        return 0;
    }
    along = -along;
    for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
         point = static_cast<PathPoint0051b980 *>(point->previous8)) {
        if (!(along > point->length10)) {
            offset = point->length10 - along;
            return point;
        }
        along -= point->length10;
    }
    offset = along;
    return 0;
}

/* derived name; its note stands at the declaration */
PathLengths Object016ab1d8::shiftedLengths(float shift) const
{
    float ahead = FrontRest;
    float behind = BackRest;
    if (shift > 0.0f) {
        if (ahead < shift) {
            behind += ahead;
            ahead = 0.0f;
        } else {
            ahead -= shift;
            behind += shift;
        }
    } else {
        shift = -shift;
        if (behind < shift) {
            ahead += behind;
            behind = 0.0f;
        } else {
            ahead -= shift;
            behind += shift;
        }
    }
    const PathLengths lengths = {ahead > 1.0f ? ahead : 1.0f, behind > 1.0f ? behind : 1.0f};
    return lengths;
}

/* derived name; its note stands at the declaration */
void pointCounts(float back, float front, int count, int &backCount, int &frontCount)
{
    const float scale = 1.0f / (front + back) * count;
    backCount = int(scale * back + 1.0f) + 1;
    frontCount = int(scale * front + 1.0f) + 1;
}
