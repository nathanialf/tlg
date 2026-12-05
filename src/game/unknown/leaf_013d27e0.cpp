/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: two pairs of floats of the record at +0x258 of the object
 * at +0x8, each pair indexed by a side (0 or 1). Not traced further. */
struct Record013d27e0 { /* derived name */
    u8 unknown0[0x910];
    float unknown910; /* +0x910: side 0's weight */
    u8 unknown914[0x34];
    float unknown948; /* +0x948: side 1's weight */
    u8 unknown94c[0x114];
    float unknowna60; /* +0xa60: side 0's blend */
    float unknowna64; /* +0xa64: side 1's blend */
};

struct Owner013d27e0 { /* derived name */
    u8 unknown0[0x258];
    Record013d27e0 *record; /* +0x258 */
};

struct Object013d27e0 { /* derived name */
    u8 unknown0[0x8];
    Owner013d27e0 *owner; /* +0x8 */
};

/* derived names: the weight and the blend of a side, each picked in turn
 * from one local array of the pair (FUN_01477fe0's form) */
float FUN_013d27e0(Object013d27e0 *self, int side) /* derived name */
{
    const Record013d27e0 *record = self->owner->record;
    float values[2] = {record->unknown910, record->unknown948};
    float weight = values[side];
    values[0] = record->unknowna60;
    values[1] = record->unknowna64;
    float blend = values[side];
    return (1.0f - blend) * weight;
}
