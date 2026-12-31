/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

extern const char D_15251ec[]; /* "" */
extern const char D_15c2836[]; /* "Failed to restart the request (%d)" */
extern const char D_15c2859[]; /* "Failed to restart the request (%s)" */

int FUN_00ed8740(int code, int, int line, const char *format, ...);       /* derived name */
int FUN_00efab60(u32 id, Object00efb0a0 **object);                        /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object);                                 /* derived name */
void *FUN_00efb180(Object00efb0a0 *object, const char *name, u32 *index); /* derived name */
void FUN_00ed8a80(SndxInstance05a8e008 *instance,
                  const Setting00ed8a80 *setting); /* derived name */
int FUN_00edbff0(Player00edd500 *parent, SndxInstance05a8e008 *owner,
                 const PlayerSetupHead00edbff0 *setup, Player00edd500 **out); /* derived name */
void FUN_00ede020(Player00edd500 *player, float rate);                        /* derived name */
void FUN_00ede120(Player00edd500 *player, f32 seconds);                       /* derived name */

/* derived name: every instance's step of `seconds`: one in state 5 (its
 * resource was registered again) finds its request again by name and goes to
 * state 2, or to 3 with the error kept; one in state 2 starts its player and
 * goes to 3; one in state 3 hands its players the states newly set, its
 * crossfaders and them the time */
void FUN_00ed5f20(f32 seconds) /* derived name */
{
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, 0, 0);
    u32 i;
    for (i = 0; i < count; ++i) {
        SndxInstance05a8e008 *instance = instances[i];
        Player00edd500 *player;
        if (instance->state == 5) {
            const Setting00ed8a80 *request;
            char name[256];
            int found = 0;
            for (player = instance->players.prev->player; player;
                 player = player->link.prev->player)
                sndxPlayerSetState(player, 6);
            request = reinterpret_cast<const Setting00ed8a80 *>(
                requestAt(instance->object, instance->unknown100));
            if (!request) {
                instance->unknown30 = FUN_00ed8740(-11, 0, 2642, D_15c2836, instance->unknown100);
            } else {
                copyName(name,
                         request->offsetC
                             ? reinterpret_cast<const char *>(
                                   request->offsetC + reinterpret_cast<s64>(&request->offsetC))
                             : D_15251ec,
                         sizeof(name));
                sndxObjectRelease(instance->object);
                instance->object = 0;
                if (FUN_00efab60(instance->unknown34, &instance->object) < 0) {
                    instance->unknown30 =
                        FUN_00ed8740(-11, 0, 2655, D_15c2836, instance->unknown100);
                } else {
                    FUN_00efb0a0(instance->object);
                    request = static_cast<const Setting00ed8a80 *>(
                        FUN_00efb180(instance->object, name, &instance->unknown100));
                    if (!request) {
                        sndxObjectReadUnlock(instance->object);
                        instance->unknown30 = FUN_00ed8740(-11, 0, 2679, D_15c2859, name);
                    } else {
                        instance->setup.head.kind = 0x80;
                        instance->setup.request = instance->unknown100;
                        FUN_00ed8a80(instance, request);
                        sndxObjectReadUnlock(instance->object);
                        FUN_00ed8520(instance, true);
                        instance->state = 2;
                        found = 1;
                    }
                }
            }
            if (!found)
                instance->state = 3;
        }
        if (instance->state == 2) {
            int result;
            if (sndxCompareAndSwap(&instance->state, 2, 3) != 2)
                continue;
            sndxInstanceLock(instance);
            instance->unknownF0 |= 2;
            sndxInstanceUnlock(instance);
            result = FUN_00edbff0(0, instance, &instance->setup.head, 0);
            if (result < 0) {
                instance->unknown30 = result;
                continue;
            }
            sndxInstanceLock(instance);
            instance->unknownF0 |= 4;
            sndxInstanceUnlock(instance);
        }
        if (instance->state == 3) {
            Player00edd500 *next;
            for (player = instance->players.prev->player; player; player = next) {
                u8 states;
                f32 step;
                next = player->link.prev->player;
                states = instance->playing.unknown28 & ~instance->playing.unknown29;
                if (states) {
                    u32 left = states;
                    u32 state;
                    for (state = 0; state < 8; ++state) {
                        if (left & 1)
                            sndxPlayerSetState(player, state);
                        left >>= 1;
                        if (!left)
                            break;
                    }
                }
                step = (instance->playing.isSet(21) ? instance->playing.unknown7c : 1.0f) * seconds;
                if (sndxXfadersStep(instance->xfaders, instance->unknown531, &instance->scope,
                                    step) == 1)
                    instance->unknown532 = 1;
                FUN_00ede020(player, step);
                FUN_00ede120(player, step);
            }
        }
    }
}
