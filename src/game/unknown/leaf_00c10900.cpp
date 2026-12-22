/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_ease_curve.h"
#include "tlg_types.h"

int FUN_00e03630(void *vm, const CallArguments583950 *arguments); /* derived name */
int FUN_00c09610(void *vm, const CallArguments583950 *arguments); /* derived name */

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
    case 0:
        return easeCurve(clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f), 0.0f, 1.0f);
    case 1:
        return easeCurve(clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f), 0.0f, 0.0f);
    case 2:
        return easeCurve(clamp(clamp(time, 0.0f, duration) / duration, 0.0f, 1.0f), 1.0f, 1.0f);
    }
    return time / duration;
}

/* derived names: when the frame is two deeper than the depth given, the
 * depth is restored and a call appended one deeper: with a duration, the
 * blend (FUN_00e03630) with its weight at the time given as a share of the
 * duration; without one, FUN_00c09610. Called by FUN_0058a580 and
 * FUN_00c11a00. */
void FUN_00c10900(CallFrame583950 *frame, void *node, int depth, float duration, float share,
                  Target00c10900 *target, Source00c10900 *source, int count,
                  int mode) /* derived name */
{
    if (frame->depth - 2 != depth)
        return;
    frame->depth = depth;
    if (duration > 0.0f) {
        Blend583950 blend;
        blend.weight = blendWeight(share * duration, duration, mode);
        blend.unknown8 = 0;
        blend.shape = target;
        blend.view = target;
        blend.sourceId = source ? source->id : 0;
        blend.sourceView = source;
        blend.count = count;
        blend.unknown34 = 0;
        blend.node = node;
        frame->pushDeeper(FUN_00e03630, blend);
    } else {
        frame->pushDeeper(FUN_00c09610);
    }
}
