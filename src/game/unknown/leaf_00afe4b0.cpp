/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what a segment's object at +0x98 is: on while its int at
 * +0x30 is set */
struct Owner00afe4b0 { /* derived name */
    u8 unknown0[0x30];
    int on; /* +0x30 */
};

/* derived names: a segment, 0xb0 bytes: its start and end, how far along
 * it the point is at +0x30, and its owner at +0x98 */
struct Segment00afe4b0 { /* derived name */
    Float4A start;       /* +0x0 */
    Float4A end;         /* +0x10 */
    u8 unknown20[0x10];
    float along; /* +0x30 */
    u8 unknown34[0x64];
    Owner00afe4b0 *owner; /* +0x98 */
    u8 unknowna0[0x10];
};

/* derived names: the segments at +0x48 */
struct Segments00afe4b0 { /* derived name */
    u8 unknown0[0x48];
    Segment00afe4b0 *segments; /* +0x48 */

    void pointBack(int index, Float4A *point, float back) const; /* derived name */
};

static const float EPSILON = 1e-5f; /* derived name */

/* derived names: the point of a segment, moved back along it: where the
 * point is on the segment (its fraction between 0 and 1) and the segment's
 * owner is on, the point between its ends, else its end; then `back` along
 * the segment's direction (unit length, zero for a segment no longer than
 * the epsilon) taken off. Nothing without a point to write */
// NONMATCHING: 2/94 single-unit, 402 bytes against 400 (round 1183C, 2 compiles): the base keeps the flag as an
// int after its phi (`movzx eax, al; test eax, eax`; an int here folds away), computes the point between the ends
// as three differences, three products and three sums (a vector form: all loads first, `push rbx` for the sixth
// lane address), and from there the registers differ throughout
void Segments00afe4b0::pointBack(int index, Float4A *point, float back) const
{
    const Segment00afe4b0 &segment = segments[index];
    const float along = segment.along;
    const int on = !(along < 0.0f) && !(along > 1.0f) && segment.owner && segment.owner->on;
    if (!point)
        return;
    if (on)
        *point =
            Float4A(segment.start.x + (segment.end.x - segment.start.x) * along,
                    segment.start.y + (segment.end.y - segment.start.y) * along,
                    segment.start.z + (segment.end.z - segment.start.z) * along, segment.start.w);
    else
        *point = segment.end;
    const float dx = segment.end.x - segment.start.x;
    const float dy = segment.end.y - segment.start.y;
    const float dz = segment.end.z - segment.start.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - EPSILON * EPSILON > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    point->x = point->x - dx * back * scale;
    point->y = point->y - dy * back * scale;
    point->z = point->z - dz * back * scale;
}
