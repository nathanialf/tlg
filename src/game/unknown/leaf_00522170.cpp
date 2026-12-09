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
// Round 1651E (six compiles, the IR read from build/base/game/single/...lto.bc): the build's IR
// is `fadd z2, x2`, fixed when the constructor is optimised alone (x then z LOADED through the
// reference: Reassociate puts the later load first, docs/COOKBOOK.md 36945) and kept in the caller,
// where the two squares tie. The base wants `fmul x; fmul z; fadd x2, z2` AFTER the direction's
// stores, the step length loaded as a float (a second float use at the first InstCombine) and
// loaded with the points' pointer BEFORE next and previous are zeroed (constructor arguments).
// Excluded by bytes: the sum from the constructor's arguments (unchanged); the sum in the caller
// times node->length or path->stepLength after a three-argument constructor (the order flips to
// the base's, but the step length becomes an int load copied to the node: 86/142); the caller's
// square root passed as a fourth argument (the squares are computed before the stores: 111/141);
// a default constructor and the caller filling the node with a local step length (the order and
// the float load are the base's, 132/141: the two loads come after the zeroing); the
// constructor's sum written z first (132/141: the z square is multiplied first).
// What remains: a form where x and z are values of equal rank (not two loads, not two arguments)
// in the function that multiplies by the step length, after the constructor's stores.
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
