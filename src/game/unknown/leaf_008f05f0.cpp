/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_notanumber.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b06b0.h"
#include "tlg_libc.h"

/* derived names: a ripple of the given amount and size added to the simulations of the water
 * target's two modifiers (FUN_008f2f80's sibling, which adds one to a layer): nothing while the
 * game's +0x19c is about zero, without a render target, or for an amount that is not a number. x
 * and z are taken into the node's scale (+0x50); each force is the amount over 30 times the
 * target's own applyForce for that modifier, skipped when about zero. The first modifier's flag
 * 0x20 and the second's missing boundary flag leave it alone; only the second's height follows
 * the size (at most 1). */
void FUN_008f05f0(Object016b06b0 *target, float amount, float x, float z, float size,
                  float scale) /* derived name */
{
    float inverse = 0.0f;
    if (size >= 0.1f) {
        inverse = 20.0f / size;
        inverse = inverse < 40.0f ? inverse : 40.0f;
    }
    if (fabsf(D_5938c40->unknown19c) < 1e-5f)
        return;
    if (!target->unknown38 || isNotANumber(amount))
        return;
    const float width = size * 0.4f < 0.5f ? size * 0.4f : 0.5f;
    x *= target->scale50.x;
    z *= target->scale50.z;
    if (Object016b54b8 *first = target->held40.get()) {
        if (first->canRipple() && !(first->unknown5c & 0x20)) {
            const float force = amount * (1.0f / 30.0f) * target->applyForce[0];
            if (fabsf(force) >= 1e-5f) {
                Ripple008f2f80 ripple(force, size, x, z, rand() / (float)RAND_MAX * 255.0f, inverse,
                                      width, 1.0f, scale);
                FUN_00b21930(&first->simulation, &ripple);
            }
        }
    }
    if (Object016b54b8 *second = target->held48.get()) {
        if (second->canRipple() && second->boundaryFlag) {
            const float force = amount * (1.0f / 30.0f) * target->applyForce[1];
            if (fabsf(force) >= 1e-5f) {
                Ripple008f2f80 ripple(force, size, x, z, rand() / (float)RAND_MAX * 255.0f, inverse,
                                      width, size * 0.5f < 1.0f ? size * 0.5f : 1.0f, scale);
                FUN_00b21930(&second->simulation, &ripple);
            }
        }
    }
}
