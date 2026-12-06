/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013e7030.h"

using namespace fade013e7030;

/* derived names: the owner FUN_0102f960 reads at +0x8: flags at +0x1c0,
 * bit 0 holding the fade back. The rest is not traced. */
struct Owner0102f960 { /* derived name */
    u8 unknown0[0x1c0];
    u32 flags; /* +0x1c0 */
};

/* derived names: Object013e7030's fields under that owner */
struct Object0102f960 { /* derived name */
    u8 unknown0[0x8];
    Owner0102f960 *owner;         /* +0x8 */
    FadeControl013e7030 *control; /* +0x10 */
    u8 unknown18[0x48];
    float value;    /* +0x60 */
    float time;     /* +0x64 */
    float duration; /* +0x68 */
};

/* derived names: the sine fade of FUN_013e7030 (leaf_013e7030.cpp) fading
 * in only while bit 0 of the owner's flags is clear, with no restart kept
 * and the state written once (one select); called by 0x1027778 */
void FUN_0102f960(Object0102f960 *self) /* derived name */
{
    if (self->control->restart) {
        self->control->state = 0;
        self->value = 0.0f;
        self->time = 0.0f;
    }
    const bool fadingIn = self->control->direction == 1;
    const bool held = (self->owner->flags & 1) != 0;
    const bool forward = !held && fadingIn;
    if (forward)
        self->time += self->control->step / self->duration;
    else
        self->time -= self->control->step / self->duration;
    self->time = clamp(self->time, 0.0f, 1.0f);
    const float t = self->time;
    if (t < 0.5f)
        self->value = easeInSine(t * 2.0f) * 0.5f;
    else
        self->value = easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    self->control->state = forward ? 1 : self->value > 1e-8f ? 2 : 0;
}

/* derived names: the same fade, byte for byte FUN_0102f960's; called by
 * 0x1277e88 */
void FUN_01280050(Object0102f960 *self) /* derived name */
{
    if (self->control->restart) {
        self->control->state = 0;
        self->value = 0.0f;
        self->time = 0.0f;
    }
    const bool fadingIn = self->control->direction == 1;
    const bool held = (self->owner->flags & 1) != 0;
    const bool forward = !held && fadingIn;
    if (forward)
        self->time += self->control->step / self->duration;
    else
        self->time -= self->control->step / self->duration;
    self->time = clamp(self->time, 0.0f, 1.0f);
    const float t = self->time;
    if (t < 0.5f)
        self->value = easeInSine(t * 2.0f) * 0.5f;
    else
        self->value = easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    self->control->state = forward ? 1 : self->value > 1e-8f ? 2 : 0;
}
