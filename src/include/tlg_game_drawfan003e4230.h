/* src/include/tlg_game_drawfan003e4230.h: the drawing of a fan, an inline
 * function of the debug drawing (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_DRAWFAN003E4230_H
#define TLG_GAME_DRAWFAN003E4230_H

#include "tlg_types.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: a direction turned about the y axis by an angle in degrees.
 * The rotation is this function's own: its four uses in FUN_003e4230 share
 * one stack slot (rbp-0x40 at 0x3e4286, 0x3e42c1, 0x3e4365 and 0x3e4400),
 * where the four results have one each. */
inline Float4A turnedAboutY(const Float4A &direction, float angle)
{
    const Object00206a90 rotation(lane(VECTOR_Y.v, 0), lane(VECTOR_Y.v, 1), lane(VECTOR_Y.v, 2),
                                  angle);
    return FUN_01343bb0(direction, rotation.rotation);
}

/* derived names: a fan drawn for debugging ("Ai2DrawFan", FUN_003e27d0, makes
 * the command whose slot 3 calls it): the corner, the direction of its middle,
 * the colour, its angle in degrees and its radius. The lines are not in this
 * build: the corner and the colour are not read, and what is left is the
 * directions of the two sides and of the points along the arc. The arc is cut
 * into sixteen parts when it is shorter than 3.2, else into parts of 0.6, no
 * part under one degree. Inline: it lies after its file's static initializer
 * (0x3e3e90) and reads that file's copy of VECTOR_Y (0x57d2280). */
inline void FUN_003e4230(void *target, const Float4A &corner, const Float4A &direction, u32 colour,
                         float angle, float radius)
{
    if (!target)
        return;
    const Float4A side = turnedAboutY(direction, angle * -0.5f);
    const Vec4 otherSide = turnedAboutY(direction, angle * 0.5f).vector();
    const float length = angle * 0.017453292f * radius;
    if (length > 0.00001f) {
        const float part = length < 3.2f ? length / 16.0f : 0.6f;
        float step = part / length * angle;
        step = step > 1.0f ? step : 1.0f;
        const float last = angle - step;
        float turned = 0.0f;
        while (turned < last) {
            turned += step;
            const Vec4 point = turnedAboutY(side, turned).vector();
        }
        const Vec4 end = turnedAboutY(side, angle).vector();
    }
}

#endif
