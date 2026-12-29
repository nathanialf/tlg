/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_decal.h"
#include "tlg_lua_bindings.h"

extern const float D_15251c0[11]; /* derived: the rates by speed */

/* derived names: what FUN_00301ea0 hands over as the owner; only the speed
 * is read here, kept to [0.01, 10] and stored back (0x343d5d) */
struct Object00343b70 {
    Color00c8abb0 approach(const Color00c8abb0 &from, const Color00c8abb0 &to, float step);

    u8 unknown0[0x68]; /* not traced */
    float speed68;     /* +0x68 */
};

static inline void setLanes(Array05943280<float> &lanes,
                            const Color00c8abb0 &color) /* derived name */
{
    lanes[0] = color.r / 255.0f;
    lanes[1] = color.g / 255.0f;
    lanes[2] = color.b / 255.0f;
    lanes[3] = color.a / 255.0f;
    lanes[4] = color.intensity;
}

/* FUN_00343b70: a color brought nearer to another by a step of time: red,
 * green, blue, alpha and the intensity as five floats, each moved at 60
 * frames a second by the rate of the speed (FUN_00fdac40's work on one
 * float), the whole frames one at a time and the rest in proportion */
// NONMATCHING: 25 of 262 instructions, 1224 of 1062 bytes. It differs from
// 0x343b88 on, the cause is open
Color00c8abb0 Object00343b70::approach(const Color00c8abb0 &from, const Color00c8abb0 &to,
                                       float step) /* derived name */
{
    Array01343a80<float> value;
    Array01343a80<float> target;
    value.resize(5);
    target.resize(5);
    setLanes(value, from);
    setLanes(target, to);
    speed68 = clamp(speed68, 0.01f, 10.0f);
    const float speed = clamp(speed68, 0.0f, 10.0f);
    unsigned index = (unsigned)speed;
    index = index < 9 ? index : 9;
    const float part = speed - (float)index;
    const float rate = (1.0f - part) * D_15251c0[index] + part * D_15251c0[index + 1];
    const float frames = step * 59.999996f;
    const int whole = (int)frames;
    const float fraction = frames - (float)whole;
    for (unsigned i = 0; i < 5; ++i) {
        const float distance = target.at(i) - value.at(i) > 0.0f ? target.at(i) - value.at(i)
                                                                 : value.at(i) - target.at(i);
        if (distance >= 1e-10f) {
            for (int left = whole; left > 0; --left)
                value.at(i) = value.at(i) + (target.at(i) - value.at(i)) * rate;
            value.at(i) = value.at(i) + fraction * rate * (target.at(i) - value.at(i));
        } else {
            value.at(i) = target.at(i);
        }
    }
    Color00c8abb0 result;
    result.r = u8(value[0] * 255.0f);
    result.g = u8(value[1] * 255.0f);
    result.b = u8(value[2] * 255.0f);
    result.a = u8(value[3] * 255.0f);
    result.intensity = value[4];
    return result;
}
