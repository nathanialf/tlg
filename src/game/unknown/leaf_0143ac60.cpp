/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: the object FUN_0143ac60 works on, as far as it reads it: how
 * the input is taken at +0x51c, the state at +0x520 (0 idle, 1 held, 2
 * falling back), two flags and a level from 0 to 1 with its scale and
 * their product. The class is not traced. */
struct Owner0143ac60 { /* derived name */
    u8 unknown0[0x51c];
    int mode;  /* +0x51c */
    int state; /* +0x520 */
    u8 unknown524[0x4];
    int active;  /* +0x528: the state is not 0 */
    int started; /* +0x52c: the input came on while the state was 0 */
    float level; /* +0x530 */
    float scale; /* +0x534 */
    float value; /* +0x538: the scale times the level */
};

/* derived names: the clock of the frame, as far as it is read here */
struct Clock0143ac60 { /* derived name */
    u8 unknown0[0x8];
    int unknown8; /* +0x8: not zero puts the state back to 0 */
    u8 unknownc[0x8];
    float elapsed; /* +0x14 */
};

/* derived names: the frame's input, as far as it is read here */
struct Frame0143ac60 { /* derived name */
    u8 unknown0[0x10];
    Clock0143ac60 *clock; /* +0x10 */
    u8 unknown18[0x50];
    float duration; /* +0x68: the time the level takes from 0 to 1 */
    u8 unknown6c[0x68];
    int enabled; /* +0xd4 */
    u8 unknownd8[0x278];
    int enabledOf[1]; /* +0x350: one per index; its extent not traced */
};

/* derived names: one input of the owner: the bits it answers to at +0x8
 * against the ones that are down at +0xc, and its index at +0x10 */
struct Input0143ac60 {    /* derived name */
    Owner0143ac60 *owner; /* +0x0 */
    u32 buttons;          /* +0x8 */
    u32 mask;             /* +0xc */
    int index;            /* +0x10 */
};

/* derived name: one frame of the input's level: the input is on when one of
 * its bits is down and the frame lets it through (by the owner's mode); it
 * starts the level again from 0 when it comes on in state 0, the level
 * rises while it is on and falls back while it is off, kept from 0 to 1,
 * and the state, the flags and the scaled value follow. Called twice by
 * FUN_01143a30. Class and method unknown. */
void FUN_0143ac60(Input0143ac60 *self, Frame0143ac60 *frame) /* derived name */
{
    int on = (self->buttons & self->mask) != 0;
    switch (self->owner->mode) {
    case 0:
        if (frame->enabled == 0)
            on = 0;
        break;
    case 1:
        break;
    case 2:
        if (frame->enabledOf[self->index] == 0)
            on = 0;
        break;
    default:
        on = 0;
        break;
    }
    if (frame->clock->unknown8 != 0)
        self->owner->state = 0;
    self->owner->started = self->owner->state == 0 && on;
    if (self->owner->started)
        self->owner->level = 0.0f;
    float level = self->owner->level;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    } else {
        if (on)
            level += frame->clock->elapsed / frame->duration;
        else
            level -= frame->clock->elapsed / frame->duration;
        if (level >= 0.0f)
            level = level < 1.0f ? level : 1.0f;
        else
            level = 0.0f;
    }
    self->owner->level = level;
    if (on)
        self->owner->state = 1;
    else
        self->owner->state = level > 1e-8f ? 2 : 0;
    self->owner->active = self->owner->state != 0;
    self->owner->value = self->owner->level * self->owner->scale;
}
