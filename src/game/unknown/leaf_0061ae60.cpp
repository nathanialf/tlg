/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_fixcamera.h"
#include "tlg_math.h"

/* FixCamera (tlg_game_fixcamera.h). Both messages go through the variadic
 * FUN_00c831d0 (tlg_game_log.h), whose first argument is not read, so the
 * calls leave rdi unset (D50 addendum). */

Float4A FUN_0134ab60(const Float4A &value); /* derived name; not traced */

extern const char D_158983a[]; /* "FixCamera(%s)::Term\n" */
extern const char D_158984f[]; /* "FixCamera(%s)::Init\n" */

void FUN_00afded0(FixCamera *self, int unknown, int kind); /* derived name */

FixCamera::~FixCamera()
{
    FUN_00c831d0(this, D_158983a, D_17ac870[name.index].string0);
}

/* Slot 5 of the vtable (its pointer at 0x16abf30), written as a free
 * function: calls FUN_00afded0 with 26 and 2, then logs the Init message
 * with the name's string, a tail call. Called also directly by
 * FUN_0061ab50. */
void FUN_0061ae60(FixCamera *self) /* derived name */
{
    FUN_00afded0(self, 26, 2);
    FUN_00c831d0(self, D_158984f, D_17ac870[self->name.index].string0);
}

/* The function at 0x16abf40 in the vtable, written as a free function:
 * copies the row at +0x120 of its source and FUN_0134ab60's answer for the
 * row at +0x140 into the rows at +0x60 and +0x70. */
void FUN_0061aeb0(FixCamera *self, const Source0061aeb0 *source) /* derived name */
{
    self->unknown60 = source->unknown120;
    self->unknown70 = FUN_0134ab60(source->unknown140);
}
