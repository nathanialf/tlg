/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b0bd60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ab602[41];
extern const char D_15ab62b[15];

Name D_58312ac(D_15ab602, false);
Name D_58313e0(D_15ab62b, false);

/* derived names: FUN_00b09040 eases a level toward a target over a tenth of
 * a second. The target is the frame's level, or the value of the name
 * D_58312ac among the owner's parameters (the table of 32 buckets at
 * +0x1ed8) read as a number from its text (the empty name 0); a target that
 * moves by more than 1e-5 restarts the ease from the current level. Called
 * by FUN_00719c40 with the record at +0x508 of its object. */
struct Text00b09040 /* derived name */
{
    u8 unknown0[0x38];
    Name text; /* +0x38 */
};

struct Slot00b09040 /* derived name */
{
    Text00b09040 *object; /* +0x0 */
};

struct Parameter00b09040 /* derived name */
{
    u32 hash;                /* +0x0 */
    Name name;               /* +0x4 */
    Slot00b09040 **value;    /* +0x8 */
    Parameter00b09040 *next; /* +0x10 */
};

struct Owner00b09040 /* derived name */
{
    u8 unknown0[0x1ed8];
    NameTable<Parameter00b09040, 32> parameters; /* +0x1ed8 */
};

struct Source00b09040 /* derived name */
{
    u8 unknown0[0x58];
    float level; /* +0x58 */
};

struct Frame00b09040 /* derived name */
{
    u8 unknown0[0x4];
    float elapsed; /* +0x4: the frame's time */
    u8 unknown8[0x50];
    Source00b09040 *source; /* +0x58 */
};

struct Ease00b09040 /* derived name */
{
    Owner00b09040 *owner; /* +0x0 */
    float duration;       /* +0x8 */
    float time;           /* +0xc */
    float from;           /* +0x10 */
    float target;         /* +0x14 */
    float level;          /* +0x18 */
};

void FUN_00b09040(Ease00b09040 *self, const Frame00b09040 *frame)
{
    float target = frame->source->level;
    self->duration = target == 0.0f ? 0.0f : 0.1f;
    if (Parameter00b09040 *parameter = self->owner->parameters.find(D_58312ac.index)) {
        const Name &text = (*parameter->value)->object->text;
        target = text.index ? (float)atof(text.string()) : 0.0f;
    }
    float elapsed = frame->elapsed;
    float difference = self->target - target;
    if ((difference > 0.0f ? difference : -difference) > 1e-5f) {
        self->time = 0.0f;
        self->from = self->level;
        self->target = target;
    }
    self->time += elapsed;
    float t;
    if (self->duration != 0.0f) {
        t = self->time / self->duration;
        t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
    } else
        t = 1.0f;
    self->level = self->from + (self->target - self->from) * t;
}
