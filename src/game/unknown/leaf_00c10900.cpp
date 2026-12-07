/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_types.h"

struct Object00c08c00;   /* derived name: leaf_00e03630.cpp */
struct Argument00c08c00; /* derived name: leaf_00e03630.cpp */

int FUN_00e03630(Object00c08c00 *object, Argument00c08c00 *argument); /* derived name */
int FUN_00c09610(void *vm, const CallArguments583950 *arguments);     /* derived name */

/* derived names: the three bases of what is blended to (at +0x0, +0x28 and
 * +0x40) and the two of what it is blended from (+0x0 and +0x28, an int at
 * +0x40); not traced */
struct Part00c10900 { /* derived name */
    u8 unknown0[0x28];
};

struct View00c10900 { /* derived name */
    u8 unknown0[0x18];
};

struct Shape00c10900 { /* derived name */
    u8 unknown0[0x8];
};

struct Target00c10900 : Part00c10900, View00c10900, Shape00c10900 { /* derived name */
};

struct Source00c10900 : Part00c10900, View00c10900 { /* derived name */
    int id;                                          /* +0x40 */
};

/* derived names: what FUN_00e03630 is queued with (the call's arguments
 * from +0x10): the weight, the target's and the source's parts, the count
 * and the node */
struct Blend00c10900 {        /* derived name */
    float weight;             /* +0x0 */
    void *unknown8;           /* +0x8 */
    Shape00c10900 *shape;     /* +0x10 */
    View00c10900 *view;       /* +0x18 */
    int sourceId;             /* +0x20 */
    View00c10900 *sourceView; /* +0x28 */
    int count;                /* +0x30 */
    int unknown34;            /* +0x34 */
    void *node;               /* +0x38 */
};

/* the value held between the bounds: the low bound below it, else the lesser
 * of it and the high (`vminss` of the value and the high, the low test on
 * the value) */
static inline float clamp(float value, float low, float high) /* derived name */
{
    if (value < low)
        return low;
    return value < high ? value : high;
}

/* the share of the blend done at a time: the time's fraction of the
 * duration, held in 0 to 1, through the curve the mode names (0 eased in
 * and out, 1 in, 2 out); another mode is the plain fraction */
static inline float blendWeight(float time, float duration, int mode) /* derived name */
{
    switch (mode) {
    case 0: {
        const float f = clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f);
        return f * f * ((1.0f - f) * 3.0f + f);
    }
    case 1: {
        const float f = clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f);
        return f * f * f;
    }
    case 2: {
        const float f = clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f);
        return f * ((1.0f - f) * 3.0f + f * f);
    }
    }
    return time / duration;
}

/* derived names: when the frame is two deeper than the depth given, the
 * depth is restored and a call appended one deeper: with a duration, the
 * blend (FUN_00e03630) with its weight at the time given as a share of the
 * duration; without one, FUN_00c09610. Called by FUN_0058a580 and
 * FUN_00c11a00. */
// NONMATCHING: in a mini with leaf_00c09610.cpp and leaf_00e03630.cpp 110/111, 448 bytes as the
// base's: the cases written in ascending order give the base's tests (2, 1, then 0: cookbook 1720
// and 22340); left is mode 2's last multiply, `vmulss xmm0, xmm0, xmm1` (the fraction times the
// sum) in the base, the sum times the fraction here. Compiled (round 1316D): the factors swapped and
// the sum of products `(1 - f) * 3 * f + f * f * f` give the same object: Reassociate (-ffast-math)
// rewrites a two-operand product with the higher-ranked operand (the sum) on the left
// (Reassociate.cpp:785), as mode 0's three-factor product shows in the base. A product with the
// fraction on the left is made after Reassociate (InstCombine's factorization puts the factor
// first); the next lead is what keeps mode 2's expression out of Reassociate's reach
void FUN_00c10900(CallFrame583950 *frame, void *node, int depth, float duration, float share,
                  Target00c10900 *target, Source00c10900 *source, int count,
                  int mode) /* derived name */
{
    if (frame->depth - 2 != depth)
        return;
    frame->depth = depth;
    if (duration > 0.0f) {
        Blend00c10900 blend;
        blend.weight = blendWeight(share * duration, duration, mode);
        blend.unknown8 = 0;
        blend.shape = target;
        blend.view = target;
        blend.sourceId = source ? source->id : 0;
        blend.sourceView = source;
        blend.count = count;
        blend.unknown34 = 0;
        blend.node = node;
        const unsigned size = frame->queue->size;
        const unsigned next = size + 1;
        if (next >= frame->queue->capacity)
            return;
        frame->queue->calls[size].function = reinterpret_cast<CallFunction583950>(FUN_00e03630);
        *reinterpret_cast<Blend00c10900 *>(&frame->queue->calls[size].arguments) = blend;
        frame->queue->size = next;
        ++frame->depth;
    } else {
        frame->pushDeeper(FUN_00c09610);
    }
}
