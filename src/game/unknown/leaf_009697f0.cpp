/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record009597e0.h"

/* derived names: the record's settings turned into its target's word at
 * +0x164 (the flag at +0x168 set and +0x20 cleared after it) and its mode
 * (7 with +0x44 set, else 4). A leaf; the bits' meanings are not traced. */
// NONMATCHING: 406 bytes against 409, two places (6 compiles). The level at +0x60: the base tests it
// apart (`test cl, 7` before `mov esi, ecx; and esi, 7`, 0x96988e), the build takes the flags of the
// shift's `and`; the last three parts (+0x74) are or'ed (bits 28-29 | bits 30-31) | bit 18 in the base
// (`or ecx, edx; or ecx, esi`, 0x96994e), another association in the build
void FUN_009697f0(Record009597e0 *record)
{
    Target009697f0 *target = record->target;
    target->mode2b4 = record->unknown44 == 0 ? 4 : 7;
    u32 bits = 0x10000;
    if (!record->unknown64) {
        if (record->unknown20)
            bits = record->unknown24 == 0 ? 0 : 0x2000;
        else
            bits = record->unknown28 == 0 ? 0x4000 : 0x8000;
    }
    bits |= record->unknown2c != 0;
    if (record->unknown30)
        bits |= 0x2000000;
    if (record->unknown34)
        bits |= 0x4000000;
    if (record->unknown44)
        bits |= 8;
    if (record->unknown3c)
        bits |= 0x800;
    if (record->unknown40)
        bits |= 0x1000;
    if (record->unknown48)
        bits |= 0x20000;
    const unsigned level = record->unknown60;
    if (level & 7)
        bits |= 2;
    if (level & 8)
        bits |= 0x380002;
    else
        bits |= (level & 7) << 19;
    if (record->unknown70)
        bits |= 0x8000000;
    switch (record->unknown1c) {
    case 1:
        bits |= 0x10;
        break;
    case 2:
        bits |= 0x50;
        break;
    case 3:
        bits |= 0x24;
        break;
    case 4:
        bits |= 0x64;
        break;
    }
    switch (record->unknown18) {
    case 1:
        bits = (bits & ~0x104u) | 0x100;
        break;
    case 2:
        bits = (bits & ~0x204u) | 0x200;
        break;
    case 3:
        bits = (bits & ~0x404u) | 0x400;
        break;
    }
    if (!record->unknown50)
        bits |= 0x400000;
    if (record->unknown54)
        bits |= 0x800000;
    if (!record->unknown6c)
        bits |= 0x1000000;
    const unsigned value = record->unknown74;
    bits |= (value & 8) << 15 | (value & ~3u) << 29 | (value & 3) << 28;
    if (record->unknown78 && (bits & 0x4000))
        bits |= 0x40000000;
    target = record->target;
    target->word164 = bits;
    target->written168 = 1;
    record->target->unknown20 = 0;
}
