/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: a holder of points (w 1) at +0x248, each kept once */
struct Points00cbdd00 { /* derived name */
    u8 unknown0[0x248];
    Array05943280<Float4A> points; /* +0x248 */
};

/* derived name: the magnitude of a difference */
static inline float distance00cbdd00(float a, float b) /* derived name */
{
    const float d = a - b;
    return d > 0.0f ? d : -d;
}

/* derived name: whether a point is within 1e-5 of another on each axis */
static inline bool isNear00cbdd00(const Float4A &p, const Float4 &point) /* derived name */
{
    return distance00cbdd00(p.x, point.x) < 1e-5f && distance00cbdd00(p.y, point.y) < 1e-5f &&
           distance00cbdd00(p.z, point.z) < 1e-5f;
}

/* derived names: the index of the point within 1e-5 of the given one on
 * each axis, or of the point appended (w 1) where none is (called by
 * FUN_00cbdf90). The point is made before the block grows (`mov r15d, [rsi]`
 * at 0xcbddcb) and stored in the slot after it; the append takes the count
 * the search's last test read, 0 for an empty array (`xor ebx, ebx` at
 * 0xcbddd6), so its body was in line in the unit: the slot is added empty
 * and the point assigned, the index unsigned (`mov ecx, ebx` at 0xcbde78) */
unsigned FUN_00cbdd00(Points00cbdd00 *self, const Float4 &point) /* derived name */
{
    for (unsigned index = 0; index < self->points.size(); ++index)
        if (isNear00cbdd00(self->points.at(index), point))
            return index;
    const Float4A added(point.x, point.y, point.z, 1.0f);
    const unsigned last = self->points.add();
    self->points[last] = added;
    return last;
}
