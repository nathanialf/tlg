/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_node.h"
#include "tlg_types.h"

/* derived names: the key FUN_00efb300 looks a sound up by in an object (its
 * first and last words fixed by FUN_00ee5950) and the record it finds: a
 * kind and an index, or kind 0xff for the object's request at the index */
struct SoundKey00ee5950 { /* derived name */
    u16 unknown0;
    u16 first;
    u16 second;
    u16 unknown6;
};

struct SoundRecord00ee5950 { /* derived name */
    u8 kind;
    u8 unknown1[0x3];
    u16 index; /* +0x4 */
};

/* derived name: the runtime's state at D_5a8e010, its list of nodes at +0x20 */
struct Runtime00ee5950 { /* derived name */
    u8 unknown0[0x20];
    SndxLink00edd740 *nodes; /* +0x20 */
};

extern Runtime00ee5950 *D_5a8e010; /* derived name */

int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */
int FUN_00efb300(Object00efb0a0 *object, const SoundKey00ee5950 *key,
                 const SoundRecord00ee5950 **record, int count); /* derived name */

static const u32 kRequestKind = 0xff; /* derived name */

/* derived name: the state set on every node of the runtime that plays the
 * sound the node's object holds under the key, among the nodes of the same
 * owner; the count of nodes set, or the first failure */
// NONMATCHING: 404 bytes for 388, all before the node walk equal but for the frame slots (the base: key at rbp-0x50, the
// read unlock's pair and the state change sharing rbp-0x38/-0x3c; here key at -0x40, the pair at -0x50/-0x34); the walk's
// failure exit: the base keeps the count in r12, copies it to eax each pass and leaves on `js` with the result in eax,
// this build predicates the count (`cmovs`, `shr 31; xor 1; add`). Lead: the loop's return through one variable.
// In leaf_00edd740.cpp's unit the result test is folded away (FUN_00edd740 returns 0 there), so this is its own unit.
int FUN_00ee5950(SndxNode00edd740 *node, u16 first, u16 second, int state) /* derived name */
{
    SoundKey00ee5950 key;
    key.unknown0 = 1;
    key.first = first;
    key.second = second;
    key.unknown6 = 0x4000;
    FUN_00efb0a0(node->object);
    const SoundRecord00ee5950 *record;
    u32 sound = 0;
    if (FUN_00efb300(node->object, &key, &record, 1)) {
        if (record->kind != kRequestKind) {
            sound = record->kind << 24 | record->index;
        } else {
            Object00efb0a0 *object = node->object;
            if (object && object->requestCount > record->index) {
                const s32 *slot = &object->requests[record->index];
                if (*slot) {
                    const u8 *request =
                        reinterpret_cast<const u8 *>(*slot + reinterpret_cast<s64>(slot));
                    if (request)
                        sound = request[4] << 24 | *reinterpret_cast<const u32 *>(request + 8);
                }
            }
        }
    }
    sndxObjectReadUnlock(node->object);
    SndxStateChange00ede020 change;
    change.state = state;
    int count = 0;
    for (SndxNode00edd740 *other = D_5a8e010->nodes->next; other; other = other->next->next) {
        if (other->sound == sound && other->owner == node->owner) {
            const int result = FUN_00edd740(other, &change.state, 0x2000000);
            if (result < 0)
                return result;
            count++;
        }
    }
    return count;
}
