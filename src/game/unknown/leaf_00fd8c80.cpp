/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

using namespace fade013e7030;

/* derived names: the object at +0x108 of the owner, as far as its names at
 * +0x28f8 (the block at +0x28f8, the count at +0x2900; the names of
 * leaf_004d1d80.cpp's mover sit there too) */
struct Rope00fd8c80 { /* derived name */
    u8 unknown0[0x28f8];
    Array05943280<Name> names; /* +0x28f8 */
};

/* derived names: the object at +0x100 of the owner, as far as its array of
 * named parts at +0x47d8 (func_004a0450.cpp's Component0048f8f0 has one
 * there) */
struct Condor00fd8c80 { /* derived name */
    u8 unknown0[0x47d8];
    Array05943280<Object016b9108 *> parts; /* +0x47d8 */
};

/* derived names: the owner FUN_00fd8c80 reads at +0x8 of its track */
struct Owner00fd8c80 { /* derived name */
    u8 unknown0[0x100];
    Condor00fd8c80 *condor; /* +0x100 */
    Rope00fd8c80 *rope;     /* +0x108 */
};

/* derived names: the track of the vtable 0x16c0280 (slot 3 of four), as
 * far as FUN_00fd8c80 reads and writes it: Object013e7030's fade fields, an
 * enable at +0x70, a kind at +0x74 and two flags at +0x364 and +0x368 */
struct Object00fd8c80 { /* derived name */
    u8 unknown0[0x8];
    Owner00fd8c80 *owner;         /* +0x8 */
    FadeControl013e7030 *control; /* +0x10 */
    u8 unknown18[0x48];
    float value;    /* +0x60 */
    float time;     /* +0x64 */
    float duration; /* +0x68 */
    int restarted;  /* +0x6c */
    int enabled;    /* +0x70: the fade goes forward only while it is set */
    int kind;       /* +0x74: 11 tests the rope's names, 23 the condor's parts */
    u8 unknown78[0x2ec];
    int onRope;   /* +0x364: the rope holds the name "isRope" */
    int onCondor; /* +0x368: a part of the condor is named "B_stand_onCondor" or "B_move_onCondor" */
};

/* derived names: the names the slot looks for, each a static built on its
 * first use (guards at 0x5acf2f0, 0x5acf300, 0x5acf310) */
static const Name &isRopeName() /* derived name */
{
    static const Name D_5acf2f8("isRope", false);
    return D_5acf2f8;
}

static const Name &standOnCondorName() /* derived name */
{
    static const Name D_5acf308("B_stand_onCondor", false);
    return D_5acf308;
}

static const Name &moveOnCondorName() /* derived name */
{
    static const Name D_5acf318("B_move_onCondor", false);
    return D_5acf318;
}

/* derived name: slot 3 of the vtable 0x16c0280: the sine fade of
 * FUN_013e7030, going forward while the track is enabled and its control
 * fades in, or for kind 11 while the rope holds "isRope"; kind 23 notes
 * whether the condor has a part named for standing or moving on it. */
void FUN_00fd8c80(Object00fd8c80 *self) /* derived name */
{
    if (self->control->restart) {
        self->control->state = 0;
        self->value = 0.0f;
        self->time = 0.0f;
    }
    int on = self->control->direction == 1 && self->enabled != 0;
    self->onRope = 0;
    if (self->kind == 11) {
        Rope00fd8c80 *rope = self->owner->rope;
        if (rope) {
            for (unsigned i = 0; i < rope->names.size(); ++i) {
                if (rope->names.at(i) == isRopeName()) {
                    self->onRope = 1;
                    break;
                }
            }
        }
        on = self->onRope != 0;
    }
    self->onCondor = 0;
    if (self->kind == 23) {
        Condor00fd8c80 *condor = self->owner->condor;
        if (condor) {
            for (unsigned i = 0; i < condor->parts.size(); ++i) {
                if (condor->parts.at(i)->name == standOnCondorName() ||
                    condor->parts.at(i)->name == moveOnCondorName()) {
                    self->onCondor = 1;
                    break;
                }
            }
        }
    }
    self->restarted = self->control->state == 0 && on;
    if (on)
        self->time += self->control->step / self->duration;
    else
        self->time -= self->control->step / self->duration;
    self->time = clamp(self->time, 0.0f, 1.0f);
    const float t = self->time;
    if (t < 0.5f)
        self->value = easeInSine(t * 2.0f) * 0.5f;
    else
        self->value = easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    self->control->state = on ? 1 : self->value > 1e-8f ? 2 : 0;
}
