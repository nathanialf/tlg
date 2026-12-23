/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_directionto.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_math.h"

/* derived name: FUN_0029dd30: the point a distance along the line (kept to
 * the line's length): the first point at 0, the last at the length, else the
 * segment the distance ends in and the point that far along it (the
 * segment's direction scaled by 1 / its length unless it is shorter than
 * 1e-5, the start's w); nothing for a line of fewer than two points */
void Object016a7be0::pathPointAt(Float4A &point, float along) const
{
    float clamped = distance < along ? distance : along;
    if (clamped == 0.0f) {
        point = basePath.at(0);
        return;
    }
    if (distance == clamped) {
        point = basePath.at(basePath.size() - 1);
        return;
    }
    for (unsigned i = 1; i < basePath.size(); ++i) {
        const Float4A from = basePath.at(i - 1);
        const Float4A to = basePath.at(i);
        const Vector0077bac0 step(to.x - from.x, to.y - from.y, to.z - from.z);
        const float lengthSquared = step.x * step.x + step.y * step.y + step.z * step.z;
        const float length = sqrtf(lengthSquared);
        if (length >= along) {
            const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
            const Vector0077bac0 offset(step.x * along * scale, step.y * along * scale,
                                        step.z * along * scale);
            point = from + offset;
            return;
        }
        along -= length;
    }
}

/* derived name: FUN_0029e080: the direction of the line a distance along it
 * (kept to the line's length): of the first segment at 0, of the last at the
 * length, else of the segment the distance ends in; made unit (scaled by 1 /
 * its length unless it is shorter than 1e-5), the segment end's w.
 * 0 when the segment has no length (or the line fewer than two points), else
 * 1 (callers test `cmp eax, 1`) */
int Object016a7be0::pathDirectionAt(Float4A &direction, float along) const
{
    const float clamped = distance < along ? distance : along;
    Float4A from(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A to(0.0f, 0.0f, 0.0f, 0.0f);
    if (clamped == 0.0f) {
        from = basePath.at(0);
        to = basePath.at(1);
    } else if (distance == clamped) {
        from = basePath.at(basePath.size() - 2);
        to = basePath.at(basePath.size() - 1);
    } else {
        for (unsigned i = 1; i < basePath.size(); ++i) {
            from = basePath.at(i - 1);
            to = basePath.at(i);
            const Vector0077bac0 step(to.x - from.x, to.y - from.y, to.z - from.z);
            const float length = sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
            if (length >= along)
                break;
            along -= length;
        }
    }
    if (from.x == to.x && from.y == to.y && from.z == to.z)
        return 0;
    direction = directionTo(from, to);
    return 1;
}

/* derived name: FUN_0029deb0: how far along the line its point nearest to
 * `point` lies (the sum of the segments' lengths up to it); 0 for a line of
 * fewer than two points or when the first point is the nearest */
void Object016a7be0::pathDistanceTo(const Float4A &point, float &along) const
{
    unsigned i;
    const unsigned count = basePath.size();
    const float firstX = point.x - basePath.at(0).x;
    const float firstY = point.y - basePath.at(0).y;
    const float firstZ = point.z - basePath.at(0).z;
    along = 0.0f;
    if (count < 2)
        return;
    float nearestLength = sqrtf(firstX * firstX + firstY * firstY + firstZ * firstZ);
    unsigned nearest = 0;
    for (i = 1; i < count; ++i) {
        const float x = basePath.at(i).x - point.x;
        const float y = basePath.at(i).y - point.y;
        const float z = basePath.at(i).z - point.z;
        const float length = sqrtf(x * x + y * y + z * z);
        if (nearestLength > length) {
            nearestLength = length;
            nearest = i;
        }
    }
    for (i = 1; i < nearest; ++i) {
        const float x = basePath.at(i).x - basePath.at(i - 1).x;
        const float y = basePath.at(i).y - basePath.at(i - 1).y;
        const float z = basePath.at(i).z - basePath.at(i - 1).z;
        along += sqrtf(x * x + y * y + z * z);
    }
}
