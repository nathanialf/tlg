/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived names: the path's walk along its points from the current one
 * (FUN_0051b980: the point moved along, 1 from the tail, the point's index
 * and the direction, returns the length walked, 0 at the end), the turn
 * (FUN_00517010) and the step towards another path (FUN_00521d20, as below
 * with the walk from that path's +0x270) */
float FUN_0051b980(Object016ab1d8 *path, Float4 *point, int fromTail, int *index, Float4 *direction,
                   int flag);
int FUN_00517010(Object016ab1d8 *path, float distance, int flag);
int FUN_00521d20(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance);

/* derived name: value held between low and high, low when it is below */
template <class T> static inline T clamp(T value, T low, T high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: the path walked along its points from the tail by
 * `distance` (as FUN_00521d20 walks it); 0 when the points end first */
static inline int walkFromTail(Object016ab1d8 *path, float distance)
{
    int index = 0;
    Float4 direction(0.0f, 0.0f, 0.0f, 0.0f);
    Float4 at = path->point2d0;
    while (distance > 0.0f) {
        const float walked = FUN_0051b980(path, &at, 1, &index, &direction, 0);
        distance -= walked;
        if (walked == 0.0f)
            return 0;
    }
    return 1;
}

/* derived names: the path stepped towards the other path's length by at
 * most `maximum` when the step is longer than `minimum`: its +0x330 raised
 * by the step for the walk and set back after it, the walk made by
 * FUN_00521d20 when `toOther` is set, else along the points from the tail's
 * +0x2d0 and turned by FUN_00517010 when it ends within the path's length;
 * when it fails, the tail's point is handed out; then the path is cut
 * (FUN_0051b380). Returns 1 when the step was made or not needed. */
// NONMATCHING: 29/100, 387 for 394 bytes: the walk's result is tested before the length compare (the base
// compares +0x330 with +0x348 first and tests the result in each arm, as FUN_00521d20 does); the step's add
// operands swapped.
int FUN_003b0f80(Object016ab1d8 *self, Object016ab1d8 *other, int toOther, Float4A *point,
                 float minimum, float maximum)
{
    int result = 1;
    const float step = clamp(other->length348 - self->length348, 0.0f, maximum);
    if (step > minimum) {
        const float saved = self->unknown330;
        self->unknown330 = saved + step;
        if (toOther) {
            result = FUN_00521d20(self, other, 0, step);
        } else {
            result = walkFromTail(self, step);
            if (!(self->unknown330 > self->length348) && result)
                result = FUN_00517010(self, 0.0f, 0);
        }
        if (!result) {
            const Float4 &tail = self->tail288->point;
            point->set(tail.x, tail.y, tail.z, tail.w);
        }
        self->unknown330 = saved;
        FUN_0051b380(self);
    }
    return result;
}
