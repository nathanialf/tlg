/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a segment of the path FUN_00a72830 walks, 0xc0 bytes
 * (`lea r8, [rax+rax*2]; shl r8, 6`): its two ends with a width each, its
 * unit direction and its length */
struct Segment00a6cc50 { /* derived name */
    u8 unknown0[0x50];
    Float4 start; /* +0x50: w the width there */
    Float4 end;   /* +0x60: w the width there */
    u8 unknown70[0x10];
    float directionX; /* +0x80 */
    float directionY; /* +0x84 */
    float directionZ; /* +0x88 */
    u8 unknown8c[0x24];
    float length; /* +0xb0 */
    u8 unknownb4[0xc];
};

/* derived name: the point put on the first segment (in the order given) whose
 * level reaches the limit, or on the last one: the point moves to its foot on
 * the segment, or to the nearer end when the foot falls outside, and takes the
 * width there in w; the place along the segment goes to *offset (-0.5 at the
 * start to 0.5 at the end) and the segment's index to *index. The last
 * argument is not read. */
// NONMATCHING: 31/102, 461 bytes for 465: the loop's two registers exchanged;
// the segment's start and direction loaded before the subtractions in the base
// (here the direction's z after them); the base's place is an integer phi
// (`mov r9d, 0x3f000000` / `0xbf000000`, `vmovd r9d, xmm0`, an integer store),
// as a 4-byte copy (a memcpy SROA gives an i32) of a local the branches set
// would give, here a float store
void FUN_00a6cc50(float *offset, Float4 *point, int *index, const Segment00a6cc50 *segments,
                  u32 count, const int *order, const int *levels, int limit, const void *unused)
{
    if (count == 0)
        return;
    int found = -1;
    for (u32 i = 0; i < count; ++i) {
        found = i;
        const int level = levels[order[found]];
        if (level >= 0 && level >= limit)
            break;
    }
    if (found < 0)
        return;
    const Segment00a6cc50 &s = segments[found];
    const float px = point->x;
    const float py = point->y;
    const float pz = point->z;
    const float dx = px - s.start.x;
    const float dy = py - s.start.y;
    const float dz = pz - s.start.z;
    const float along = dx * s.directionX + dy * s.directionY + dz * s.directionZ;
    float x, y, z, w, place;
    if (along >= 0.0f && along <= s.length) {
        place = along / s.length - 0.5f;
        x = s.start.x + s.directionX * along;
        y = s.start.y + s.directionY * along;
        z = s.start.z + s.directionZ * along;
        w = s.start.w;
    } else {
        const float ex = px - s.end.x;
        const float ey = py - s.end.y;
        const float ez = pz - s.end.z;
        const float toStart = sqrtf(dx * dx + dy * dy + dz * dz);
        const float toEnd = sqrtf(ex * ex + ey * ey + ez * ez);
        if (toStart > toEnd) {
            place = 0.5f;
            x = s.end.x;
            y = s.end.y;
            z = s.end.z;
            w = s.end.w;
        } else {
            place = -0.5f;
            x = s.start.x;
            y = s.start.y;
            z = s.start.z;
            w = s.start.w;
        }
    }
    *offset = place;
    point->x = x;
    point->y = y;
    point->z = z;
    point->w = w;
    *index = found;
}
