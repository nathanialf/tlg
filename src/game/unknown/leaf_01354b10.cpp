/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the path's points made again from the saved ones. The
 * points are emptied (FUN_005154c0); each saved point becomes a point of the
 * list: its length, its place with a w of 1, its direction with a w of 0
 * and, as the step, the length times the direction's horizontal size; the
 * saved points are let go; then the lengths are added up along the list,
 * behind the point numbered "PointsSerializeBaseIndex" into BackRest and
 * from it on into FrontRest (the last point's left out), that point made
 * the current one. The first argument is not read. Caller unknown. */
void FUN_01354b10(void *, Object016ab1d8 *path) /* derived name */
{
    FUN_005154c0(path);
    /* (1, 1, 1, 0), not read: the base makes it under its guard (0x57db010,
     * the value at 0x57db020) and reads it nowhere */
    static const Float4A D_57db020(1.0f, 1.0f, 1.0f, 0.0f); /* (1, 1, 1, 0): nothing reads it */
    SavedPoint01354b10 *end = path->PointsSerialize.end();
    for (SavedPoint01354b10 *it = path->PointsSerialize.begin(); it != end; ++it) {
        const Triple00d0da20 position = it->position;
        const Triple00d0da20 direction = it->direction;
        const float length = it->length;
        PathPoint0051b980 *point = new PathPoint0051b980;
        point->length10 = length;
        point->point = withW(position, 1.0f);
        point->direction30 = withW(direction, 0.0f);
        point->step14 = sqrtf(direction.x * direction.x + direction.z * direction.z) * length;
        path->appendPoint(point);
    }
    path->PointsSerialize.freeBlock();
    path->FrontRest = 0.0f;
    path->BackRest = 0.0f;
    int index = path->PointsSerializeBaseIndex;
    int passed = 0;
    for (PathPoint0051b980 *point = path->head280; point; --index) {
        if (index == 0) {
            passed = 1;
            path->unknown270 = point;
            path->unknown278 = 0.0f;
        }
        PathPoint0051b980 *next = static_cast<PathPoint0051b980 *>(point->next0);
        if (!next)
            break;
        if (passed)
            path->FrontRest += point->length10;
        else
            path->BackRest += point->length10;
        point = next;
    }
}
