/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_speed.h"

/* derived names: a value that follows a target over time: its velocity
 * toward the target blended with the last one (the blend's weight growing
 * by the time step times the rate at +0x10 until it reaches one), or set
 * outright while the rate at +0xc or the threshold at +0x24 is negative,
 * and kept between two bounds when +0x28 is set. Slot 0 of its vtable is
 * called by FUN_0143f480 (a reset, its body not traced). */
class Follower01441fd0 /* derived name */
{
  public:
    virtual void reset();

    void update(float target, float step);

  private:
    float blend;        /* +0x8: the weight of the new velocity, one when settled */
    float rate;         /* +0xc: negative to follow at once */
    float blendRate;    /* +0x10: the weight's growth per unit of time */
    float value;        /* +0x14 */
    float velocity;     /* +0x18 */
    float speed;        /* +0x1c: the velocity's size toward the target */
    float lastVelocity; /* +0x20: the velocity when the blend restarted */
    float threshold;    /* +0x24: the speed above which a settled blend restarts */
    int bounded;        /* +0x28 */
    float low;          /* +0x2c */
    float high;         /* +0x30 */
};

/* derived name: FUN_01441fd0: the value moved toward the target for a step
 * of time (FUN_0143f480 calls it last, FUN_0114f910 too) */
// NONMATCHING: 271 vs 275 bytes, two rank-order classes only: the base tests the weight
// before the speed, the constant 0.99999 in a register as ucomiss's first operand (`vmovss
// xmm7, [k]; vucomiss xmm7, xmm4; jae`), and adds the step's growth as `vaddss xmm1, xmm4,
// xmm1`; here the speed test comes first, the constant folded (`vucomiss xmm4, [k]; jbe`),
// and the add's operands swapped, whatever the source order of either (both orders
// compiled; Reassociate's ranks are the lead)
void Follower01441fd0::update(float target, float step)
{
    const float current = value;
    float toTarget = (target - current) / step;
    speed = fabsf(toTarget);
    if (rate < 0.0f || threshold < 0.0f) {
        value = target;
        if (bounded)
            value = clampTo(value, low, high);
        velocity = toTarget;
        blend = 1.0f;
        return;
    }
    float weight = blend;
    if (0.99999f < weight && threshold < speed) {
        weight = step * blendRate;
        blend = weight;
        lastVelocity = velocity;
    }
    if (weight >= 1.0f) {
        value = target;
        weight = 1.0f;
    } else {
        toTarget = (1.0f - weight) * lastVelocity + weight * toTarget;
        value = toTarget * step + current;
        weight = weight + step * blendRate;
    }
    velocity = toTarget;
    blend = weight;
    if (bounded)
        value = clampTo(value, low, high);
}
