/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived names: what the object at 0x57c9390 holds at +0x40, seen from
 * here: a current record at +0x1a0 with a flag byte at +0x2421 and a pointer
 * at +0x21c0 to a record with an int at +0x2c */
struct Member005b04b0_21c0 /* derived name */
{
    u8 unknown0[0x2c];
    int unknown2c; /* +0x2c */
};

struct Member005b04b0_1a0 /* derived name */
{
    u8 unknown0[0x21c0];
    Member005b04b0_21c0 *unknown21c0; /* +0x21c0 */
    u8 unknown21c8[0x259];
    u8 unknown2421; /* +0x2421 */
};

struct Member057c9390_40 /* derived name */
{
    u8 unknown0[0x1a0];
    Member005b04b0_1a0 *unknown1a0; /* +0x1a0 */
};

struct Object057c9390 /* derived name */
{
    u8 unknown0[0x40];
    Member057c9390_40 *unknown40; /* +0x40 */
};

extern Object057c9390 *D_57c9390;

/* derived name: slot 11 of the vtable at 0x16cb1a0; the object is not read.
 * Whether the current record has bit 3 of its flag byte set and its record at
 * +0x21c0 is in state 2 */
// NONMATCHING: 12 of 18: the record is loaded into rcx here (the 0 of the first
// test stays in eax over it) and into rax in the base, whose inner failures
// set eax again in one block (0x5b04ee).
int Object016cb1a0::slot11() const
{
    const Member057c9390_40 *owner = D_57c9390->unknown40;
    if (!owner)
        return 0;
    const Member005b04b0_1a0 *record = owner->unknown1a0;
    if (record && (record->unknown2421 & 8)) {
        const Member005b04b0_21c0 *member = record->unknown21c0;
        if (member && member->unknown2c == 2)
            return 1;
    }
    return 0;
}
