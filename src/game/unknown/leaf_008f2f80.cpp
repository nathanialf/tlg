/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_customwater.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: the point a ripple is made at (FUN_00848c20's target): its
 * x and z read (copied as words, `mov r15d, [rsi]; mov r12d, [rsi+8]`) */
struct Target00848c20 { /* derived name */
    float x;            /* +0x0 */
    float y;            /* +0x4 */
    float z;            /* +0x8 */
};

/* derived name: a float that is not a number, by its bits (the exponent all
 * ones and a mantissa: `and eax, 0x7f800000; cmp; sete` and `test ecx,
 * 0x7fffff; setne`, both computed, then `and al, cl`: the test is made
 * before the layer's, so the layer's null test splits the two) */
static inline bool isNotANumber(float value)
{
    union {
        float f;
        u32 bits;
    } word;

    word.f = value;
    return (word.bits & 0x7f800000) == 0x7f800000 && (word.bits & 0x7fffff) != 0;
}

/* derived names: a ripple of the given amount and size added to the water
 * layer's simulation at the target's x and z (FUN_00848c20 and FUN_00847550
 * call it): nothing while the game's +0x19c is about zero, for an amount
 * that is not a number, without the layer or with any of its +0x30, active,
 * +0x54 and +0x58 clear, or when the force (the amount over 30 times the
 * layer's applyForce) is about zero; the phase a random 0 to 255, the
 * inverse 20 over the size (at most 40, 0 under 0.1), the width and height
 * 0.4 and 0.5 of the size (at most 0.5 and 1) */
// NONMATCHING: 87/91 single-unit, 426 bytes as the base's (round 1595C, 5 compiles): the not-a-number
// test comes out inverted (`setne; sete; or cl, al; je` where the base has `sete; setne; and al, cl;
// jne`): FoldBranchToCommonDest merges the layer's null test with the test's negation (`and i1
// %notnull, %.not`); with the layer's test written first the null test folds into the game's +0x19c
// test instead (round 1595C)
void FUN_008f2f80(Object016b9108 *node, Target00848c20 *target, float amount, float size,
                  float scale) /* derived name */
{
    float inverse = 0.0f;
    if (size >= 0.1f) {
        inverse = 20.0f / size;
        inverse = inverse < 40.0f ? inverse : 40.0f;
    }
    const float width = size * 0.4f < 0.5f ? size * 0.4f : 0.5f;
    if (fabsf(D_5938c40->unknown19c) < 1e-5f)
        return;
    CustomWaterInteractionLayer *layer = static_cast<CustomWaterInteractionLayer *>(node);
    if (isNotANumber(amount) || !layer)
        return;
    if (!layer->active || !layer->unknown30 || !layer->unknown54 || !layer->unknown58)
        return;
    const float force = amount * (1.0f / 30.0f) * layer->applyForce;
    if (fabsf(force) < 1e-5f)
        return;
    Ripple008f2f80 ripple(force, size, target->x, target->z, rand() / (float)RAND_MAX * 255.0f,
                          inverse, width, size * 0.5f < 1.0f ? size * 0.5f : 1.0f, scale);
    FUN_00b21930(&layer->simulation, &ripple);
}
