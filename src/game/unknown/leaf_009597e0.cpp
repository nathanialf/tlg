/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record009597e0.h"

/* derived names: with a record at +0x178, asks each of the checks at +0x180
 * (the count at +0x188) through its slot 0 and returns 0 at the first that
 * answers 0; otherwise sets the int at +0x48 to
 * 12 (bit 6 of the flags at +0x1f4 set), or to the record's int at +0x4c
 * plus 6 (the record's int at +0x50 is 1) or 9, calls FUN_009697f0 on the record and FUN_00d243e0 on itself
 * and returns 1; 1 without a record. */
// NONMATCHING: the value is the base's (12 with bit 6 of +0x1f4; otherwise +0x4c plus 6 or 9) and the
// first check is the base's (element 0 asked before the loop, `mov rdi, [rax]`). Left, the loop from 1:
// the base's is not rotated (record at +0x178 reloaded at its top, then `cmp ebx, count; jae`, the
// index raised before the result's test, the record carried into the exit, `add eax, [rsi + 0x4c]`);
// this for loop is rotated (`cmp count, 1; jbe` before it, the count at the bottom, the record loaded
// after it). A while with `checkAt(i++)` after the peel undoes the peel and keeps the load after the
// loop (round 1484C, 2 compiles).
int FUN_009597e0(Object009597e0 *self) /* derived name */
{
    if (!self->unknown178)
        return 1;
    if (self->checkCount && !self->checkAt(0)->slot0())
        return 0;
    for (u32 i = 1; i < self->checkCount; i++) {
        if (!self->checkAt(i)->slot0())
            return 0;
    }
    Record009597e0 *record = self->unknown178;
    if (self->flags1f4 & 0x40)
        self->layer = 12;
    else
        self->layer = record->unknown4c + (record->unknown50 == 1 ? 6 : 9);
    FUN_009697f0(record);
    FUN_00d243e0(self);
    return 1;
}

/* derived names: with a count at +0x150, sets bit 0 of +0x38, remakes the
 * counted references at +0x68 for that count (every one released, then the
 * block sized to it and the references cleared) and applies the record
 * (FUN_009597e0, inlined) */
// NONMATCHING: everything before the inlined FUN_009597e0 is the base's (the release loop, the
// reallocation, the clearing loop; the thread flag's read is `__tls_get_addr` single-unit where the
// base reads fs:0); the inlined FUN_009597e0 carries its loop residual (see above)
void FUN_009598b0(Object009597e0 *self) /* derived name */
{
    const u32 count = self->unknown150;
    if (!count)
        return;
    self->renderableFlags |= 1;
    self->references68.resize(count);
    FUN_009597e0(self);
}
