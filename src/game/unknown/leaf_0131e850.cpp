/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sce_object001af9d0.h"
#include "tlg_types.h"

/* derived names: one input the caller names: its name and its index, 0x20 bytes */
struct Input0131e850 { /* derived name */
    const char *name;  /* +0x0 */
    u32 index;         /* +0x8 */
    u8 unknownc[0x14];
};

/* derived name: binds a table's entries to the caller's inputs: `found[i]` takes the key of
 * the entry that input i names (-1 when the table has none), and `bound[j]`, cleared first
 * (32 words), the value of the input that the entry of key `keys[j]` names */
void FUN_0131e850(const Input0131e850 *inputs, u32 inputCount, const Object001af9d0 *table,
                  const u32 *keys, u32 keyCount, const u32 *values, int *found,
                  u32 *bound) /* derived name */
{
    for (u32 i = 0; i < inputCount; ++i) {
        const Entry001af9d0 *entry =
            FUN_001af930(table, inputs[i].name, static_cast<u8>(inputs[i].index));
        found[i] = entry ? entry->unknown3 : -1;
    }
    memset(bound, 0, 32 * sizeof(u32));
    for (u32 j = 0; j < keyCount; ++j) {
        const Entry001af9d0 *entry = FUN_001af9d0(table, static_cast<u8>(keys[j]));
        for (u32 i = 0; i < inputCount; ++i) {
            if (entry->unknown2 == inputs[i].index && strcmp(entry->name(), inputs[i].name) == 0) {
                bound[j] = values[i];
                break;
            }
        }
    }
}
