/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object011e3df0.h"
#include "tlg_game_object016d6730.h"

/* FUN_011e4640: a blend begun again gives each key its part of it: the
 * further along the keys, the later it starts and ends. The blend goes on by
 * the step's time; at its end the points are kept as they are given, before
 * it only those from key unknown150 on, and the others are moved to them. */
void Member011cf340::FUN_011e4640(const Array05943280<Float4A> &points, int restart)
{
    if (restart) {
        blendPart = 0.0f;
        blend.starts[0] = 0.0f;
        blend.ends[0] = 0.0f;
        const float step = 1.0f / 26.0f; /* derived name */
        float along = step;              /* derived name */
        for (int i = 1; i < 26; ++i) {
            blend.starts[i] = along * 0.5f;
            blend.ends[i] = along + (1.0f - along) * 0.5f;
            along += step;
        }
    }
    blendPart += context->step->time / blendTime;
    if (blendPart > 1.0f) {
        blendPart = 1.0f;
        for (int i = 0; i < 26; ++i)
            blend.points[i] = points.at(i);
        return;
    }
    for (int i = 25; i >= unknown150; --i)
        blend.points[i] = points.at(i);
    FUN_014728e0(points, &blend, blendPart);
}
