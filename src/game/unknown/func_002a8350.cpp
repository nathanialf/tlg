/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_command003e4440.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"

/* derived names: FUN_002a8350 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cb0d8(D_15cb5dd, false);
Name D_57cb220(D_15cb5e6, false);

/* derived name: lane by lane, `a`'s where `value` is under the limit's lane,
 * else `b`'s (func_00470450.cpp's) */
static inline Vector4 selectBelow(float value, const Vector4 &limit, const Vector4 &a,
                                  const Vector4 &b)
{
    Vector4 result;
    for (int i = 0; i < 4; ++i)
        lane(result.v, i) = value < lane(limit.v, i) ? lane(a.v, i) : lane(b.v, i);
    return result;
}

/* derived name: a vector made unit over this file's constants: divided lane
 * by lane by the length, or by VECTOR_ONE's lane and then zero where the
 * length is under VECTOR_EPSILON's; x, y and z written back, the whole
 * vector zero for a zero length; returns the length */
static inline float normalize(Float4A &vector, const Vector4 &difference, float length)
{
    const Vector4 divisor =
        selectBelow(length, VECTOR_EPSILON, VECTOR_ONE, Vector4(length, length, length, length));
    Vector4 quotient;
    for (int i = 0; i < 4; ++i)
        lane(quotient.v, i) = lane(difference.v, i) / lane(divisor.v, i);
    const Vector4 unit = selectBelow(length, VECTOR_EPSILON, Vector4(), quotient);
    vector.x = lane(unit.v, 0);
    vector.y = lane(unit.v, 1);
    vector.z = lane(unit.v, 2);
    if (length == 0.0f)
        vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    return length;
}

/* the script C function "Ai2GetNormalize3" (FUN_002212a0 registers it):
 * reads its first argument as a vector and pushes it made unit in x, y and
 * z, then its length; returns 2 */
// NONMATCHING: 28/115, 502 bytes for 498 (two compiles): the second select's lane tests reuse
// the first's fcmp (ogt epsilon, length) and lower in the later block as `vucomiss eps, len;
// cmova` where the base has `vucomiss len, eps; cmovb` as in the first; the loads of the
// constants are scheduled in another order. The same select written `value >= limit` makes
// the first select a vector compare (worse, 472 bytes).
int FUN_002a4cd0(lua_State *state) /* derived name */
{
    Float4A vector;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8edb0(&reader, &vector);
    const Vector4 difference(vector.x, vector.y, vector.z, vector.w);
    const float length = normalize(
        vector, difference, sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z));
    FUN_00c8aa70(state, &vector);
    pushNumber(state, length);
    return 2;
}

/* the script C function "Ai2GetNormalizeXZ" (FUN_002212a0 registers it): as
 * Ai2GetNormalize3 with y taken as zero */
// NONMATCHING: 21/107, 462 bytes for 456 (one compile): Ai2GetNormalize3's residual (the
// second select's tests lowered `cmova` on swapped operands), and w is read before the length
// here, just before its division in the base; the zero vector stored ahead of the quotient.
int FUN_002a4ed0(lua_State *state) /* derived name */
{
    Float4A vector;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8edb0(&reader, &vector);
    const Vector4 difference(vector.x, 0.0f, vector.z, vector.w);
    const float length =
        normalize(vector, difference, sqrtf(vector.x * vector.x + vector.z * vector.z));
    FUN_00c8aa70(state, &vector);
    pushNumber(state, length);
    return 2;
}
