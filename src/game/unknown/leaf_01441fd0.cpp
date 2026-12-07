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

    void FUN_01441fd0(float target, float step);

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

/* FUN_01441fd0: the value moved toward the target for a step
 * of time (FUN_0143f480 calls it last, FUN_0114f910 too) */
// NONMATCHING: 271 vs 275 bytes, two rank-order classes only: the base tests the weight
// before the speed, the constant 0.99999 in a register as ucomiss's first operand (`vmovss
// xmm7, [k]; vucomiss xmm7, xmm4; jae`), and adds the step's growth as `vaddss xmm1, xmm4,
// xmm1`; here the speed test comes first, the constant folded (`vucomiss xmm4, [k]; jbe`),
// and the add's operands swapped, whatever the source order of either (both orders
// compiled; Reassociate's ranks are the lead). Round 1470S (1 compile): `weight = blend` read at
// the entry puts the weight test first (its rank below the speed test's) but loses the base's
// `vmovss xmm7, [k]; vucomiss xmm7, xmm4; jae`: that form is TranslateX86CC's flip of a compare
// whose left side is a load in the same block (X86ISelLowering.cpp 3853), so the base loads blend
// in the test's block and still tests it first: the `and` is formed after stage 1's Reassociate.
void Follower01441fd0::FUN_01441fd0(float target, float step)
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

/* derived names: the tuning of FUN_0114f910's object (the pointer at
 * +0x230 of it): whether a follower's target is held below its value */
struct Tuning0143f480 { /* derived name */
    u8 unknown0[0x780];
    int capByValue; /* +0x780 */
};

struct Owner0143f480 { /* derived name */
    u8 unknown0[0x230];
    Tuning0143f480 *tuning; /* +0x230 */
};

/* derived names: the clock whose step a follower moves by */
struct Clock0143f480 { /* derived name */
    u8 unknown0[0x14];
    float step; /* +0x14 */
};

/* derived names: the member at +0x240 of Object016c1740 (Object016d5f68,
 * tlg_game_object016c1740.h), as FUN_0143f480 reads it: its object at +0x8,
 * its clock at +0x10, whether the followers restart at +0x6c, the index of
 * their rate at +0x70 and whether they are reset at +0x2b8 */
struct Holder0143f480 { /* derived name */
    u8 unknown0[0x8];
    Owner0143f480 *owner; /* +0x8 */
    Clock0143f480 *clock; /* +0x10 */
    u8 unknown18[0x54];
    int restart;        /* +0x6c */
    unsigned rateIndex; /* +0x70 */
    u8 unknown74[0x244];
    int reset; /* +0x2b8 */
};

extern const float D_15cf620[]; /* the followers' rates by index */

/* derived name: one of FUN_0114f910's three followers (+0x208 of the
 * holder) moved toward a target: restarted at the target (kept within 0 and
 * 1) when the holder says so, its rate taken from the table or switched off
 * once settled, or set from its value, reset when asked, then the target
 * kept non-negative (and below the value when the tuning says so) and the
 * follower updated by the clock's step */
void FUN_0143f480(Holder0143f480 *holder, Follower01441fd0 *follower, int fromTable, int fromValue,
                  float target) /* derived name */
{
    if (holder->restart) {
        const float capped = target < 1.0f ? target : 1.0f;
        follower->value = target < 0.0f ? 0.0f : capped;
        follower->speed = 0.0f;
        follower->lastVelocity = 0.0f;
        follower->velocity = 0.0f;
    }
    if (fromTable == 1) {
        const float rate = D_15cf620[holder->rateIndex];
        follower->rate = rate;
        follower->blendRate = 1.0f / rate;
    } else if (0.99999f < follower->blend) {
        follower->rate = -1.0f;
        follower->blendRate = -1.0f;
    }
    if (fromValue == 1) {
        const float value = follower->value;
        if (value > 1e-5f) {
            follower->rate = value;
            follower->blendRate = 1.0f / value;
            follower->reset();
        }
    }
    if (holder->reset == 1)
        follower->reset();
    target = target > 0.0f ? target : 0.0f;
    if (holder->owner->tuning->capByValue == 1)
        target = target < follower->value ? target : follower->value;
    follower->FUN_01441fd0(target, holder->clock->step);
}
