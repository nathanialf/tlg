/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array.h"
#include "tlg_game_ragdollparameters0135b640.h"

/* derived names: FUN_005a4140 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1585712[30];

Name D_57fc988(D_1585712, false);

/* derived names: every element of the array made anew, the array's block
 * and count read again for each (`mov rsi, [rdi]` in the loop, `cmp eax,
 * [rdi+8]` at its end) */
void FUN_0135b560(Array05943280<Element0135b560> &elements) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560;
}

/* derived names: every element of the array made as a copy of the value at
 * the same index of `values` */
void FUN_0135c240(Array05943280<Element0135b560> &elements,
                  const Element0135b560 *values) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560(values[i]);
}

/* derived name: the way from one value to another, held between 0 and 1 (the two
 * dampings, 0x5a4476 and 0x5a44a1) */
static inline float dampingBetween(float from, float to, float weight)
{
    const float damping = from + (to - from) * weight;
    return damping < 0.0f ? 0.0f : (damping < 1.0f ? damping : 1.0f);
}

/* derived names: a node's parameters between two (called twice, 0x5a3584 and
 * 0x5a3674): what cannot be blended is the first one's until the weight has
 * come to its end where the mode is 3, else as soon as it is more than
 * 0.00001; the flags are either end's at the ends and both between them */
void FUN_005a43c0(int mode, Element0135b560 *result, const Element0135b560 *from,
                  const Element0135b560 *to, float weight)
{
    const float limit = mode != 3 ? 0.00001f : 1.0f;
    result->unknown0 = (weight == 0.0f   ? from->unknown0
                        : weight == 1.0f ? to->unknown0
                                         : to->unknown0 | from->unknown0) &
                       ~7u;
    const Element0135b560 *chosen = weight < limit ? from : to;
    result->unknown0 |= chosen->unknown0 & 7;
    result->unknown4 = chosen->unknown4;
    result->targetFilter = chosen->targetFilter;
    result->nonContactGroup = chosen->nonContactGroup;
    result->mass = from->mass + (to->mass - from->mass) * weight;
    result->linearDamping = dampingBetween(from->linearDamping, to->linearDamping, weight);
    result->angularDamping = dampingBetween(from->angularDamping, to->angularDamping, weight);
    result->maxLinearVelocity =
        from->maxLinearVelocity + (to->maxLinearVelocity - from->maxLinearVelocity) * weight;
    result->maxAngularVelocity =
        from->maxAngularVelocity + (to->maxAngularVelocity - from->maxAngularVelocity) * weight;
    result->inverseInertia = chosen->inverseInertia;
    const Float4A ratio = to->inverseInertiaRatio;
    result->inverseInertiaRatio =
        Float4A((ratio.x - from->inverseInertiaRatio.x) * weight + from->inverseInertiaRatio.x,
                (ratio.y - from->inverseInertiaRatio.y) * weight + from->inverseInertiaRatio.y,
                (ratio.z - from->inverseInertiaRatio.z) * weight + from->inverseInertiaRatio.z,
                from->inverseInertiaRatio.w);
    result->restitution = from->restitution + (to->restitution - from->restitution) * weight;
    result->friction = from->friction + (to->friction - from->friction) * weight;
    result->gravityFactor =
        from->gravityFactor + (to->gravityFactor - from->gravityFactor) * weight;
    const Float4A translation = to->shapeTranslation;
    result->shapeTranslation =
        Float4A((translation.x - from->shapeTranslation.x) * weight + from->shapeTranslation.x,
                (translation.y - from->shapeTranslation.y) * weight + from->shapeTranslation.y,
                (translation.z - from->shapeTranslation.z) * weight + from->shapeTranslation.z,
                from->shapeTranslation.w);
    result->shapeRotation = slerp(from->shapeRotation, to->shapeRotation, weight);
}
