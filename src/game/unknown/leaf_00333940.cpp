/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* derived name: a value held between two bounds, the high one tested first,
 * each bound returned on its own: the three ways meet in one return */
static inline float bounded(float value, float low, float high)
{
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

/* derived names: the script C function "CondorSlideCalcTransLimit"
 * (FUN_002212a0's registration): reads two directions and four values;
 * pushes, for a cosine between the directions that is not negative, the
 * blend from the second value to the first by the cosine, else the blend
 * from the second value to the fourth (an angle of 135 to 180 degrees) or
 * the third (any other) by minus the cosine; returns 1 */
// NONMATCHING: 98 of 149 equal, 751 bytes for 787: everything to the cosine's sign test is
// the base's, and the far/wide choice is the base's address select (`cmova r14, r15;
// cmovb r14, r15`); left: the base's first clamp of the cosine is branches (`ja` to the 1.0,
// `jae` to the cosine, else -1.0, three ways into one block before the branchless second
// clamp), where bounded()'s three returns fold into selects here (`vmaxss`, `vcmpltss`
// blend). 3 compiles.
int FUN_00333940(lua_State *state) /* derived name */
{
    Float4A direction;
    ArgumentReader00c8c290 directionReader(state);
    FUN_00c8edb0(&directionReader, &direction);
    Float4A other;
    ArgumentReader00c8c290 otherReader(state, 1);
    FUN_00c8edb0(&otherReader, &other);
    float near = 0.0f, middle = 0.0f, wide = 0.0f, far = 0.0f;
    ArgumentReader00c8c290 nearReader(state, 2);
    FUN_00c8d380(&nearReader, &near);
    ArgumentReader00c8c290 middleReader(state, 3);
    FUN_00c8d380(&middleReader, &middle);
    ArgumentReader00c8c290 wideReader(state, 4);
    FUN_00c8d380(&wideReader, &wide);
    ArgumentReader00c8c290 farReader(state, 5);
    FUN_00c8d380(&farReader, &far);
    const float cosine = direction.x * other.x + direction.y * other.y + direction.z * other.z;
    float limit;
    if (cosine >= 0.0f) {
        limit = cosine * near + (1.0f - cosine) * middle;
    } else {
        const float clamped = bounded(cosine, -1.0f, 1.0f);
        const float angle =
            acosf(clamped < -1.0f ? -1.0f : (clamped < 1.0f ? clamped : 1.0f)) * 57.295776f;
        const float &end = (angle < 135.0f || angle > 180.0f) ? far : wide;
        limit = (cosine + 1.0f) * middle - cosine * end;
    }
    pushNumber(state, limit);
    return 1;
}
