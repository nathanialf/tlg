/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0064cbc0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5811240(D_15cb5dd, false);
Name D_5811244(D_15cb5e6, false);

/* derived name: the distance from a point to a segment. The point is held
 * against the perpendicular through the segment's start (0x64cde6 on) and
 * against the sphere over the segment (0x64ce08); between them the distance
 * is measured to the segment's line, its direction VECTOR_Z where it has no
 * length (0x64ce3a), else to the start or to the end. Both callers are in
 * FUN_0064a1f0 (0x64a6e8, 0x64a872), which hands over the lanes of the start
 * and of the point */
// NONMATCHING: 134 of 160 instructions, 729 of 731 bytes. The three products
// of the first sum have their factors the other way round (0x64cde6, 0x64cdeb,
// 0x64cdf8); the base takes the differences of y and z as they are needed
// (0x64cfc4 to 0x64cff0) and sums y, z, then x at the end (0x64d00c to 0x64d022)
float FUN_0064cd80(const Float4A &end, float startX, float startY, float startZ, float pointX,
                   float pointY, float pointZ)
{
    const Float4A start(startX, startY, startZ, 0.0f);
    const Float4A point(pointX, pointY, pointZ, 0.0f);
    const Float4A segment = end - start;
    const Float4A fromStart = point - start;
    const Float4A fromPoint = end - point;
    const float ahead = segment.x * fromStart.x + segment.y * fromStart.y + segment.z * fromStart.z;
    const float before =
        fromPoint.x * segment.x + fromPoint.y * segment.y + fromPoint.z * segment.z;
    Float4A offset = fromPoint;
    if (ahead >= 0.0f && before >= 0.0f) {
        const Float4A unit = normalizedOr(segment, VECTOR_Z);
        const float along = unit.x * fromStart.x + unit.y * fromStart.y + unit.z * fromStart.z;
        offset = start - point + unit * along;
    } else if (ahead < 0.0f) {
        offset = Float4A(-fromStart.x, -fromStart.y, -fromStart.z, -fromStart.w);
    }
    return lengthOf(offset);
}
