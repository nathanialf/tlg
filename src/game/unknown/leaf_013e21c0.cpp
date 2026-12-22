/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_step00fb5c50.h"
#include "tlg_libc.h"

/* derived name: the level, slot 8 of the vtable at 0x16d49f8 (and slot 3 of
 * the one at 0x16ca738): the target's value at +0x1cc as the context fades
 * it, 0 without a target. The fade eases the pair kept for the value in the
 * context's table (at half the value's offset in the target) from its
 * first float towards the value by (1 - cos(pi t)) / 2, kept within 0 and 1,
 * and stores the result as the pair's second. Class unknown. */
float FUN_013e21c0(Stepper00fb5c50 *, StepContext00fb5c50 *context)
{
    if (!context->holder8d8)
        return 0.0f;
    StepTarget00fb5c50 *target = context->holder8d8->target();
    if (!target)
        return 0.0f;
    const float *value = &target->unknown1cc;
    if (!context->holder8d8)
        return *value;
    unsigned offset = reinterpret_cast<const char *>(value) -
                      reinterpret_cast<const char *>(context->holder8d8->target160.get());
    /* the pair's byte offset in the table, kept as 32 bits (`add ebx, ebx;
     * and ebx, -4`, then added unscaled) */
    unsigned at = offset / 2 * sizeof(float);
    float *pair =
        reinterpret_cast<float *>(reinterpret_cast<char *>(context->table68->values) + at);
    float weight = (1.0f - cosf(context->time270 * 3.14159265f)) * 0.5f;
    weight = weight < 0.0f ? 0.0f : (weight < 1.0f ? weight : 1.0f);
    pair[1] = pair[0] + weight * (*value - pair[0]);
    return pair[1];
}
