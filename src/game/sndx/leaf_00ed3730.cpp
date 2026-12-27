/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sndx_math.h"

static const float kSndxPi = 3.1415927f; /* derived name */

/* derived name: the whole number at or below `x`; `x` itself outside an
 * int's range */
static inline float sndxFloor(float x) /* derived name */
{
    if (x < -2147483648.0f || x > 2147483648.0f)
        return x;
    float whole = static_cast<float>(static_cast<int>(x));
    if (x < 0.0f && x - whole < 0.0f)
        whole = whole - 1.0f;
    return whole;
}

/* derived name: `x` without its sign, on the float's bits */
static inline float sndxAbs(float x) /* derived name */
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = x;
    bits.u &= 0x7fffffff;
    return bits.f;
}

/* derived name: `angle` brought into -pi to pi */
static inline float sndxWrapAngle(float angle) /* derived name */
{
    angle -= sndxFloor(angle / (2.0f * kSndxPi)) * 2.0f * kSndxPi;
    if (angle > kSndxPi)
        angle -= 2.0f * kSndxPi;
    if (angle < -kSndxPi)
        angle += 2.0f * kSndxPi;
    return angle;
}

/* derived name: the sine's series to the eleventh power, for `x` within a
 * quarter turn of 0 */
static inline float sndxSinSeries(float x) /* derived name */
{
    const float x2 = x * x;
    return x * (x2 * (x2 * (x2 * (x2 * (x2 * -2.5052108e-08f + 2.7557319e-06f) + -1.9841270e-04f) +
                            8.3333338e-03f) +
                      -0.16666667f) +
                1.0f);
}

/* derived name: the sine of `angle` (radians) */
float FUN_00ed3730(float angle) /* derived name */
{
    angle = sndxWrapAngle(angle);
    if (angle == 0.0f)
        return 0.0f;
    if (angle == kSndxPi / 2.0f)
        return 1.0f;
    if (angle == -kSndxPi / 2.0f)
        return -1.0f;
    if (sndxAbs(angle) < kSndxPi / 2.0f)
        return sndxSinSeries(angle);
    if (angle < 0.0f)
        return sndxSinSeries(-kSndxPi - angle);
    return sndxSinSeries(kSndxPi - angle);
}

/* derived name: the cosine of `angle` (radians), the sine's series a quarter
 * turn on */
float FUN_00ed38d0(float angle) /* derived name */
{
    angle = sndxWrapAngle(angle);
    if (angle == 0.0f)
        return 1.0f;
    if (angle == kSndxPi / 2.0f || angle == -kSndxPi / 2.0f)
        return 0.0f;
    if (angle < 0.0f)
        return sndxSinSeries(angle + kSndxPi / 2.0f);
    return sndxSinSeries(kSndxPi / 2.0f - angle);
}

/* derived name: the natural logarithm of `x`, from the float's own exponent
 * and the series of (m - 1) / (m + 1), m within the square root of 2 of 1 */
static inline float sndxLog(float x) /* derived name */
{
    union {
        float f;
        s32 i;
    } bits;

    bits.f = x;
    if (bits.i <= 0)
        return (bits.i & 0x7fffffff) == 0 ? -__builtin_inff() : -__builtin_nanf("");
    const s32 fraction = bits.i & 0x7fffff;
    s32 below = fraction;
    s32 above = fraction - 0x800000;
    s32 word = bits.i;
    if (fraction < 0x3504f4) {
        below = fraction - 0x800000;
        above = fraction;
        word -= 0x800000;
    }
    const float s = static_cast<float>(above) / static_cast<float>(below + 0x1800000);
    /* 0xb17218: the logarithm of 2, in 2^-24 */
    const float power = static_cast<float>(((word >> 23) - 126) * 0xb17218) * 5.9604645e-08f;
    const float s2 = s * s;
    return power + s * (s2 * (s2 * 0.41397473f + 0.66647732f) + 2.0000005f);
}

/* derived name: `x` to the power `y`; multiplied out where `y` is whole */
float FUN_00ed3a00(float x, float y) /* derived name */
{
    const int whole = static_cast<int>(y);
    if (y < 0.0f) {
        if (x < 0.0f && y - static_cast<float>(whole) > 0.0f)
            return 0.0f;
        return 1.0f / FUN_00ed3a00(x, -y);
    }
    if (y == 0.0f)
        return 1.0f;
    if (sndxAbs(y - static_cast<float>(whole)) <= 1e-06f) {
        float power = 1.0f;
        for (int i = 0; i < whole; i++)
            power *= x;
        return power;
    }
    if (x == 0.0f)
        return 0.0f;
    return sndxExp(sndxLog(x) * y);
}
