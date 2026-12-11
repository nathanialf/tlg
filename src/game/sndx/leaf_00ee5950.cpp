/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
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

/* derived name: the runtime's state at D_5a8e010: the link at +0x20 that
 * leads to the first of its players (each player's link at +0x28 to the
 * next); the words around it are not read here */
struct Runtime00ee5950 { /* derived name */
    u8 unknown0[0x20];
    PlayerLink00edc860 *players; /* +0x20 */
};

extern Runtime00ee5950 *D_5a8e010; /* derived name */

int FUN_00efb0a0(Object00efb0a0 *object); /* derived name */
int FUN_00efb300(Object00efb0a0 *object, const SoundKey00ee5950 *key,
                 const SoundRecord00ee5950 **record, int count); /* derived name */

static const u32 kRequestKind = 0xff; /* derived name */

/* derived name: the state set on every player of the runtime that plays
 * `sound` among those with `player`'s id; the count of players set, or the
 * first failure (inline in FUN_00ee5950: its change is the frame's first slot,
 * shared with the read unlock's count, rbp-0x38) */
static int setSoundState(Player00edd500 *player, u32 sound, int state) /* derived name */
{
    SndxStateChange00ede020 change;
    change.state = state;
    int count = 0;
    for (Player00edd500 *other = D_5a8e010->players->player; other;
         other = other->sibling.prev->player) {
        if (other->sound == sound && other->id == player->id) {
            const int result = FUN_00edd740(other, &change.state, 0x2000000);
            if (result < 0) {
                count = result;
                break;
            }
            count++;
        }
    }
    return count;
}

/* derived name: the state set on every player of the runtime that plays the
 * sound the player's object holds under the key, among the players of the
 * same id; the count of players set, or the first failure */
// In leaf_00edd740.cpp's unit the result test is folded away (FUN_00edd740 returns 0 there), so this is its own unit.
int FUN_00ee5950(Player00edd500 *player, u16 first, u16 second, int state) /* derived name */
{
    const SoundRecord00ee5950 *record;
    SoundKey00ee5950 key;
    key.unknown0 = 1;
    key.first = first;
    key.second = second;
    key.unknown6 = 0x4000;
    FUN_00efb0a0(player->object);
    u32 sound = 0;
    if (FUN_00efb300(player->object, &key, &record, 1)) {
        if (record->kind != kRequestKind) {
            sound = record->kind << 24 | record->index;
        } else {
            Object00efb0a0 *object = player->object;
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
    sndxObjectReadUnlock(player->object);
    return setSoundState(player, sound, state);
}
