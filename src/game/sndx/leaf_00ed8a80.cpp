/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"

/* derived name: where a self-relative offset leads, counted from the base of
 * the instance's resource, 0 for none */
static inline s64 resourceOffset(const SndxInstance05a8e008 *instance, const s32 *offset)
{
    const char *data =
        *offset != 0 ? reinterpret_cast<const char *>(*offset + reinterpret_cast<s64>(offset)) : 0;
    return data ? reinterpret_cast<s64>(data) - reinterpret_cast<s64>(instance->object->base) : 0;
}

/* derived name: the instance takes a setting: its flags and values, and when
 * bit 0 of the flags is set, its records' parameters under the instance's
 * lock */
void FUN_00ed8a80(SndxInstance05a8e008 *instance, const Setting00ed8a80 *setting) /* derived name */
{
    instance->unknown40 = resourceOffset(instance, &setting->offsetC);
    const u32 flags = setting->flags;
    if (flags & 2)
        instance->unknownF9 = 1;
    if (flags & 4)
        instance->unknownFA = 1;
    if (flags & 8)
        instance->flags |= 0x1000;
    if (flags & 0x10)
        instance->unknownFC = 1;
    instance->unknownF3 = setting->unknown4;
    instance->unknown42c = setting->volume * (1.0f / 16384);
    if (!(flags & 1))
        return;
    sndxInstanceLock(instance);
    for (const Record00ed8a80 *record = &setting->first; record; record = record->next()) {
        switch (record->kind) {
        case 2: {
            const Send00ed8a80 *sends = record->sends;
            for (u32 i = 0; i < record->count; ++i) {
                const Send00ed8a80 &send = sends[i];
                FUN_00edb7d0(&instance->parameters, 0x23 + i, send.unknown0);
                FUN_00edb7d0(&instance->parameters, 0x2b + i, send.unknown1);
                FUN_00edb7d0(&instance->parameters, 0x33 + i, send.unknown2);
                FUN_00edb7d0(&instance->parameters, 0x3b + i, send.unknown4 * (1.0f / 16384));
                FUN_00edb7d0(&instance->parameters, 0x43 + i, send.unknown6 * (1.0f / 4096));
            }
            break;
        }
        case 3: {
            const Place00ed8a80 *places = record->places;
            for (u32 i = 0; i < record->count; ++i) {
                const Place00ed8a80 &place = places[i];
                FUN_00edb7d0(&instance->parameters, 0x4b + place.index, place.unknown1);
                FUN_00edb7d0(&instance->parameters, 0x53 + place.index,
                             place.unknown2 * (1.0f / 16384));
            }
            break;
        }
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
    sndxInstanceUnlock(instance);
}
