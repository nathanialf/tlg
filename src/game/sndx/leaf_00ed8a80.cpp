/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"

/* derived names: a setting an instance takes (FUN_00ed8a80): flags, a byte, a
 * 16-bit volume (1.0 as 16384), a self-relative offset into the resource at
 * +0xc, then from +0x10 a chain of records, each its kind, a count, the
 * self-relative offset of the next (0 ends the chain) and its values */
struct Send00ed8a80 { /* derived name: a record of kind 2's entry, 8 bytes */
    u8 unknown0;
    u8 unknown1;
    u16 unknown2;
    u16 unknown4; /* 1.0 as 16384 */
    u16 unknown6; /* 1.0 as 4096 */
};

struct Place00ed8a80 { /* derived name: a record of kind 3's entry, 4 bytes */
    u8 index;
    u8 unknown1;
    u16 unknown2; /* 1.0 as 16384 */
};

struct Record00ed8a80 { /* derived name */
    u8 kind;
    u8 count;
    s16 next2; /* +0x2: from this field to the next record, 0 for none */

    union {
        Send00ed8a80 sends[1];   /* kind 2 */
        Place00ed8a80 places[1]; /* kind 3 */
        u8 byteValue;            /* kind 7 */
        f32 floatValue;          /* kinds 0x41 and 0x42 */
        u32 wordValue;           /* kind 0x43 */
        s32 offset;              /* kind 9: self-relative, 0 for none */
    };

    const Record00ed8a80 *next() const
    {
        return next2 != 0
                   ? reinterpret_cast<const Record00ed8a80 *>(next2 + reinterpret_cast<s64>(&next2))
                   : 0;
    }
};

struct Setting00ed8a80 { /* derived name */
    u32 flags;
    u8 unknown4;
    u8 unknown5;
    u16 volume; /* +0x6: 1.0 as 16384 */
    u8 unknown8[0x4];
    s32 offsetC;          /* +0xc: self-relative, 0 for none */
    Record00ed8a80 first; /* +0x10 */
};

/* derived name: where a self-relative offset leads, counted from the base of
 * the instance's resource, 0 for none */
static inline s64 resourceOffset(const SndxInstance05a8e008 *instance, const s32 *offset)
{
    const char *data =
        *offset != 0 ? reinterpret_cast<const char *>(*offset + reinterpret_cast<s64>(offset)) : 0;
    return data ? reinterpret_cast<s64>(data) - instance->object->base : 0;
}

/* derived name: the instance takes a setting: its flags and values, and when
 * bit 0 of the flags is set, its records' parameters under the instance's
 * lock */
// NONMATCHING: 220/229 single-unit, 969 bytes both (round 1481S), placement only: the
// tries' zero store before `mov r15d, 1` and the lock pointer's spill in the base (after
// them here), and each of cases 2 and 3 zeroes its index (`xor r12d`/`xor ebx`) before
// the count's `cmp ..., 0` in the base, after the `je` here (an edge block of its own:
// PHIElimination's critical-edge split, the cause in the source not found); FUN_00edb7d0
// stays defined and equal in a mini with its unit
void FUN_00ed8a80(SndxInstance05a8e008 *instance, const Setting00ed8a80 *setting) /* derived name */
{
    instance->unknown40 = resourceOffset(instance, &setting->offsetC);
    const u32 flags = setting->flags;
    if (flags & 2)
        instance->unknownF9 = 1;
    if (flags & 4)
        instance->unknownFA = 1;
    if (flags & 8)
        instance->unknownD0 |= 0x1000;
    if (flags & 0x10)
        instance->unknownFC = 1;
    instance->unknownF3 = setting->unknown4;
    instance->unknown42c = setting->volume * (1.0f / 16384);
    if (!(flags & 1))
        return;
    sndxSpinLock(&instance->lock10c);
    for (const Record00ed8a80 *record = &setting->first; record; record = record->next()) {
        switch (record->kind) {
        case 2:
            for (u32 i = 0; i < record->count; ++i) {
                const Send00ed8a80 &send = record->sends[i];
                FUN_00edb7d0(&instance->parameters, 0x23 + i, send.unknown0);
                FUN_00edb7d0(&instance->parameters, 0x2b + i, send.unknown1);
                FUN_00edb7d0(&instance->parameters, 0x33 + i, send.unknown2);
                FUN_00edb7d0(&instance->parameters, 0x3b + i, send.unknown4 * (1.0f / 16384));
                FUN_00edb7d0(&instance->parameters, 0x43 + i, send.unknown6 * (1.0f / 4096));
            }
            break;
        case 3:
            for (u32 i = 0; i < record->count; ++i) {
                const Place00ed8a80 &place = record->places[i];
                FUN_00edb7d0(&instance->parameters, 0x4b + place.index, place.unknown1);
                FUN_00edb7d0(&instance->parameters, 0x53 + place.index,
                             place.unknown2 * (1.0f / 16384));
            }
            break;
        case 7:
            FUN_00edb7d0(&instance->parameters, 0, record->byteValue);
            break;
        case 9:
            instance->unknown48 = resourceOffset(instance, &record->offset);
            break;
        case 0x41:
            FUN_00edb7d0(&instance->parameters, 0x22, record->floatValue);
            break;
        case 0x42:
            if (record->floatValue > 0.0f)
                instance->unknown558 = 1.0f / record->floatValue;
            break;
        case 0x43:
            instance->unknown55c = record->wordValue;
            break;
        }
    }
    sndxSpinUnlock(&instance->lock10c);
}
