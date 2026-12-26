/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_request00759270.h"
#include "tlg_game_transform00c587f0.h"

/* derived name: a point put through a matrix, w 1, as func_00a104a0.cpp's */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

/* derived names: the tracker taken over by the part, with the direction of
 * its record; then, seen from the rotation and the point, whether the record
 * runs to the side of x or away from it, and the way walked from the point
 * tracked once that way and once the other: whether each was answered and
 * the answer. The two requests are written as FUN_00759270's: the first ends
 * before the second is made (its array is freed at 0x756820 to 0x75685c), and
 * the second is constructed whole in the same place of the frame (0x756865 to
 * 0x7568ce) */
void FUN_007563b0(Part00799560 *part, TrackerC00799560 *tracker, const Float4A &turn,
                  const Float4A &point) /* derived name */
{
    part->tracker = *tracker;
    if (!part->tracker.values.isSet)
        return;
    const PathPoint00b0bbf0 &record = part->records.at(part->tracker.values.index);
    part->direction = record.direction;
    Matrix01343890 frame;
    FUN_01343890(&frame, turn, point);
    const Matrix01343890 back = inverse(frame);
    const int upward = transformPoint(back, record.end.unaligned()).x >=
                       transformPoint(back, record.position.unaligned()).x;
    {
        Request00759270 request;
        request.index = tracker->values.index;
        request.upward = upward;
        request.point = tracker->unknown0;
        request.flags = part->id;
        FUN_007a5aa0(part->records.begin(), &request);
        part->tracker.values.hasFound[0] = request.answered != 0;
        if (part->tracker.values.hasFound[0])
            part->tracker.values.found[0] = request.found;
    }
    {
        Request00759270 request;
        request.index = tracker->values.index;
        request.upward = !upward;
        request.point = tracker->unknown0;
        request.flags = part->id;
        FUN_007a5aa0(part->records.begin(), &request);
        part->tracker.values.hasFound[1] = request.answered != 0;
        if (part->tracker.values.hasFound[1])
            part->tracker.values.found[1] = request.found;
    }
}
