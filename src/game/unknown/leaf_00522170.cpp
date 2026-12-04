/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names throughout: a path of points kept as a list of 0x40-byte
 * nodes (`mov edi, 0x40` before operator new), each with the direction and
 * length of the step to the next point, appended by FUN_00522170 from a
 * range of an array of points (its caller FUN_003c42d0). */
struct PathNode00522170 {
    PathNode00522170 *next;     /* +0x0 */
    PathNode00522170 *previous; /* +0x8 */
    float length;               /* +0x10 */
    float flatLength;           /* +0x14: the length's share across the ground */
    u8 pad18[0x8];
    Float4A position;  /* +0x20 */
    Float4A direction; /* +0x30 */

    PathNode00522170(float length_, const Float4A &position_, const Float4A &direction_)
        : next(0), previous(0), length(length_)
    {
        position = position_;
        direction = direction_;
        updateFlatLength();
    }

    void updateFlatLength()
    {
        flatLength = sqrtf(direction.x * direction.x + direction.z * direction.z) * length;
    }
};

struct Points00522170 {
    Float4A *data; /* +0x0 */
    int count;     /* +0x8 */
};

struct Path00522170 {
    u8 pad0[0x280];
    PathNode00522170 *head; /* +0x280 */
    PathNode00522170 *tail; /* +0x288 */
    u8 pad290[0xa8];
    float stepLength; /* +0x338 */
    u8 pad33c[0xc];
    float totalLength; /* +0x348 */

    void append(PathNode00522170 *node)
    {
        if (head) {
            tail->next = node;
            node->previous = tail;
            node->next = 0;
            tail = node;
        } else {
            head = node;
            tail = node;
            node->next = 0;
            node->previous = 0;
        }
    }
};

/* derived name: the square of the vectors' epsilon (1e-5), one ulp under the
 * float nearest 1e-10 (tlg_game_vector.h's VECTOR_EPSILON_SQ_VALUE) */
static const float kMinimumLengthSquared00522170 = 1e-5f * 1e-5f;

/* the points from first up to end (all of them when end is negative) appended
 * to the path, the last node pointed at each new one */
// NONMATCHING: 140/141, the new node's ground length adds the squares as `vaddss xmm1, xmm2, xmm1` (z first) where the base has `xmm1, xmm1, xmm2`; the last node's (from memory) is equal
int FUN_00522170(Path00522170 *path, const Points00522170 *points, int first,
                 int end) /* derived name */
{
    int count = points->count;
    if (end >= 0)
        count = end;
    for (int i = first; i < count; ++i) {
        const Float4A &point = points->data[i];
        PathNode00522170 *last = path->tail;
        Float4A direction = point;
        direction.x -= last->position.x;
        direction.y -= last->position.y;
        direction.z -= last->position.z;
        float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        bool moved = lengthSquared - kMinimumLengthSquared00522170 > 0.0f;
        float length = sqrtf(lengthSquared);
        float scale = moved ? 1.0f / length : 0.0f;
        direction.x *= scale;
        direction.y *= scale;
        direction.z *= scale;
        last->direction = direction;
        path->tail->length = length;
        path->tail->updateFlatLength();
        path->append(new PathNode00522170(path->stepLength, points->data[i], direction));
        path->totalLength += length;
    }
    return 1;
}
