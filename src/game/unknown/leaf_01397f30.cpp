/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: the function at 0x16cfae8 (a slot of the vtable around
 * it; not traced): when its argument's record at +0x10 is present, sets the
 * argument's int at +0x1c to 2 when the object's flag at +0x60 is set, else
 * 1, and the record's four words at +0xf0 to the object's two at +0x9c and
 * 1.0 twice; then sets the values at +0x1c0 of the record at +0x5b0 of that
 * record (two pairs of the object's ints, the rest 0) and the int at +0x20c
 * to 1; returns 1. FUN_01397b50's values with other fields; FUN_013984e0 is
 * the same body over the fields 0x38 further. The classes and the return
 * type are not traced. */
struct Values01397f30 { /* derived name */
    int values[6];
    int rest[6];
};

struct Record01397f30 { /* derived name */
    u8 unknown0[0x1c0];
    Values01397f30 values; /* +0x1c0 */
    u8 unknown1f0[0x1c];
    int unknown20c; /* +0x20c */
};

struct Holder01397f30 { /* derived name */
    u8 unknown0[0xf0];
    int unknownf0;   /* +0xf0 */
    int unknownf4;   /* +0xf4 */
    float unknownf8; /* +0xf8 */
    float unknownfc; /* +0xfc */
    u8 unknown100[0x4b0];
    Record01397f30 *unknown5b0; /* +0x5b0 */
};

struct Argument01397f30 { /* derived name */
    u8 unknown0[0x10];
    Holder01397f30 *unknown10; /* +0x10 */
    u8 unknown18[4];
    int unknown1c; /* +0x1c: 2 or 1 */
};

struct Object01397f30 { /* derived name */
    u8 unknown0[0x60];
    bool unknown60; /* +0x60 */
    u8 unknown61[0x2b];
    int unknown8c; /* +0x8c: the record's fifth value */
    int unknown90; /* +0x90: the record's sixth value */
    u8 unknown94[8];
    int unknown9c; /* +0x9c */
    int unknowna0; /* +0xa0 */
    int unknowna4; /* +0xa4: the record's first value */
    int unknowna8; /* +0xa8: the record's second value */
};

// NONMATCHING: 0 of 48, object 182 bytes, base 252: the base keeps a 24-byte local on the stack
// (stack guard; zeroed by vxorps at -0x20 and a qword at -0x10), stores 0 at +0x1d8 and copies the
// local's last 16 bytes to +0x1e0; here the local is promoted (the loop's memset survives stage 1,
// the module's SROA removes it). The construct that keeps such a local through SROA is not found.
int FUN_01397f30(Object01397f30 *self, Argument01397f30 *argument) /* derived name */
{
    Holder01397f30 *holder = argument->unknown10;
    if (holder) {
        argument->unknown1c = self->unknown60 ? 2 : 1;
        holder->unknownf0 = self->unknown9c;
        holder->unknownf4 = self->unknowna0;
        holder->unknownf8 = 1.0f;
        holder->unknownfc = 1.0f;
    }
    Record01397f30 *record = argument->unknown10->unknown5b0;
    Values01397f30 values;
    values.values[0] = self->unknowna4;
    values.values[1] = self->unknowna8;
    values.values[2] = 0;
    values.values[3] = 0;
    values.values[4] = self->unknown8c;
    values.values[5] = self->unknown90;
    for (int i = 0; i < 6; ++i)
        values.rest[i] = 0;
    record->values = values;
    record->unknown20c = 1;
    return 1;
}
