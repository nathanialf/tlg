/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a node's position at +0x120 */
struct Node005030f0 { /* derived name */
    u8 unknown0[0x120];
    Float4 position; /* +0x120 */
};

struct End005030f0 { /* derived name */
    u8 unknown0[0x28];
    Node005030f0 *node; /* +0x28 */
};

/* derived names: the segment between two ends, used when +0x548 is set */
struct Segment005030f0 { /* derived name */
    u8 unknown0[0x530];
    End005030f0 *first;  /* +0x530 */
    End005030f0 *second; /* +0x538 */
    u8 unknown540[0x8];
    int active; /* +0x548 */
};

struct World005030f0 { /* derived name */
    u8 unknown0[0x8c8];
    Segment005030f0 *segment; /* +0x8c8 */
};

struct Game005030f0 { /* derived name */
    u8 unknown0[0x38];
    World005030f0 *world; /* +0x38 */
};

extern Game005030f0 *D_57c9390;

/* derived names: the point of the world's segment nearest `point` (the
 * segment between the positions of its two ends, used when +0x548 is set)
 * stored in `nearest`, the offset from it to the point in `offset`; returns
 * whether the point is nearer than `radius`. The direction is the ends'
 * difference over its length, (1, 0, 0, 1) for ends that meet; each
 * difference and sum keeps the w of its left side. */
// NONMATCHING: 10/117, 514 bytes for 542 (two compiles). The base loads all
// eight lanes of the two ends first (the w lanes as integers) and stores the
// nearest point lane by lane in each arm, then takes the offset from the
// stored values in registers; the build copies an end with one 16-byte move
// and reads the nearest point back. Value copies of the ends (Float4's
// lanewise constructor) became one 16-byte load and extracts (6/120, 561
// bytes): the original's vector type copies and assigns lane by lane. The
// dot's terms are x, z, y in the base. The shared `return false` block also
// takes the last compare's false arm (`mov al, 1; jb ret`), where the build
// has setb.
bool FUN_005030f0(const Float4 *point, Float4 *nearest, Float4 *offset,
                  float radius) /* derived name */
{
    const Segment005030f0 *segment = D_57c9390->world->segment;
    if (!segment->active)
        return false;
    const Float4 &start = segment->first->node->position;
    const Float4 &end = segment->second->node->position;
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float dz = end.z - start.z;
    float length = sqrtf(dx * dx + dy * dy + dz * dz);
    Float4 direction;
    if (length != 0.0f) {
        float inverse = 1.0f / length;
        direction = Float4(inverse * dx, inverse * dy, inverse * dz, end.w);
    } else {
        direction = Float4(1.0f, 0.0f, 0.0f, 1.0f);
    }
    float along = (point->x - start.x) * direction.x + (point->y - start.y) * direction.y +
                  (point->z - start.z) * direction.z;
    if (along < 0.0f)
        *nearest = start;
    else if (along > length)
        *nearest = end;
    else
        *nearest = Float4(along * direction.x + start.x, along * direction.y + start.y,
                          along * direction.z + start.z, direction.w);
    *offset = Float4(point->x - nearest->x, point->y - nearest->y, point->z - nearest->z, point->w);
    return sqrtf(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) < radius;
}
