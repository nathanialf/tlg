/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

extern s32 D_5a8e0a0; /* the players' lock */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it, eight tests read it (0xee839e) */
extern volatile s32 D_5a8e0f0; /* derived name: every player is traced */
extern const char D_15c3922[]; /* "Invalid transition index (%d)\n" */
extern const char D_15c3b01[]; /* "Empty transition actions\n" */

static const u32 kTraceObject = 0x80000;       /* derived name */
static const u32 kSoundTransition = 0x2000000; /* derived name: the kind in a player's `sound` */

int FUN_00eeadf0(int code, int, int line, const char *format, ...); /* derived name */
int FUN_00ed2c10(char *to, size_t size, const char *format, ...);   /* derived name */
int FUN_00ef08f0(void *context, u32 id, const char *name, void *arguments, u32 unknown4,
                 void *result); /* derived name */

/* derived name: what a word of a resource leads to, told by its distance from
 * the word, 0 for none (0xee7c27, 0xee80d2) */
static inline const void *placeOf(const s32 *word) /* derived name */
{
    return *word ? reinterpret_cast<const u8 *>(word) + *word : 0;
}

/* derived name: a transition of a resource by its index, 0 for none */
static inline const Transition00ee7b70 *transitionAt(const Object00efb0a0 *object,
                                                     u32 index) /* derived name */
{
    if (!object || index >= object->transitionCount)
        return 0;
    return static_cast<const Transition00ee7b70 *>(placeOf(&object->transitions[index]));
}

/* derived name: a transition started (slot 11, the word at 0x57ad8b8): its
 * evaluator, tracks, tempos and groups at their first values, the slots its
 * silent actions name marked, the player put on the bus's list, all under the
 * players' lock; -7 for an index the resource does not have (line 363), -8 for
 * a transition without actions (line 367) */
// NONMATCHING: in the diagnostic, not linked, with leaf_00eeac70.cpp beside it: 1620 bytes for
// 1591, 248 of 326 the base's. Left: the silent bits' address (0xee7e13: kept at
// rbp-0x48 over the tracks' names and read back at 0xee7f7a in the base), the tempos' (0xee7efe:
// the second to the fourth are written from the first one's address) and the two registers of the
// tracks' walk (0xee7e77 to 0xee7ef1)
int FUN_00ee7b70(Player00ef0800 *player, const RequestSetup00edf320 *setup) /* derived name */
{
    int result;
    const Transition00ee7b70 *transition;
    sndxSpinLock(&D_5a8e0a0);
    transition = transitionAt(player->object, setup->request);
    if (!transition) {
        result = FUN_00eeadf0(-7, 0, 363, D_15c3922, setup->request);
    } else if (!transition->actionCount) {
        result = FUN_00eeadf0(-8, 0, 367, D_15c3b01);
    } else {
        Bus05a8e0a8 *bus;
        bool stops = false;
        u32 i;
        player->sound = setup->request | kSoundTransition;
        if (transition->flags & 2) {
            player->flags |= 2;
            stops = true;
        }
        player->stops = stops;
        player->owner->unknownF6 = 1;
        player->place = reinterpret_cast<const u8 *>(transition) - player->object->base;
        player->unknown4b8 = 0;
        bus = D_5a8e0a8;
        player->trackCount = bus->trackCount;
        player->frame = 0;
        player->unknown4c0 = -1;
        player->unknown4c4 = -1;
        player->unknown4bd = 0;
        player->unknown860 = 0;
        player->unknown4be = 0;
        player->evaluator.object = player->object;
        player->evaluator.scope = &player->owner->scope;
        player->evaluator.function = FUN_00ef08f0;
        player->evaluator.globals = bus->levels;
        player->evaluator.locals = player->levels;
        player->evaluator.frame = 0;
        player->evaluator.globalCount = 32;
        player->evaluator.localCount = 8;
        player->evaluator.frameCount = 4;
        player->evaluator.context = player;
        sndxClear(player->levels, sizeof(player->levels));
        sndxClear(player->frames, sizeof(player->frames));
        sndxClear(player->unknown868, sizeof(player->unknown868));
        sndxClear(player->unknown8e8, sizeof(player->unknown8e8));
        sndxClear(player->silent, sizeof(player->silent));
        sndxClear(player->slotGroups, sizeof(player->slotGroups));
        for (i = 0; i < bus->trackCount; ++i) {
            Track00ef0050 *track = &player->tracks[i];
            track->unknown10 = 0;
            track->unknown14 = 0;
            track->unknown12c = 0;
            FUN_00ed2c10(track->name, sizeof(track->name), "Track%d", i);
            sndxClear(&track->values.changed, sizeof(track->values.changed));
            sndxClear(&track->values.set, sizeof(track->values.set));
        }
        for (i = 0; i < 4; ++i) {
            Tempo00ee7b70 *tempo = &player->tempos[i];
            tempo->active = i == 0;
            tempo->tempo = 120.0f;
            tempo->beats = 4;
            tempo->unit = 4;
            tempo->beatTime = 500000;
            tempo->unknown18 = 0;
            tempo->unknown20 = 0;
            sndxClear(tempo->position, sizeof(tempo->position));
        }
        for (i = 0; i < 4; ++i)
            player->unknown5e0[i].active = false;
        for (i = 0; i < 4; ++i) {
            player->groups[i].active = false;
            player->groups[i].set = false;
        }
        for (i = 0; i < transition->actionCount; ++i) {
            const Action00ee7b70 *action =
                static_cast<const Action00ee7b70 *>(placeOf(&transition->actions[i]));
            if (action->flags & 2) {
                const u32 word = action->slot >> 5;
                const u32 bit = action->slot & 31;
                player->silent[word] = (player->silent[word] & ~(1u << bit)) | (1u << bit);
            }
        }
        linkMove(&bus->players, &player->link);
        if ((D_179efa0 & kTraceObject) || D_5a8e0f0 != 0)
            FUN_00eeb160(player, "Trans-Start");
        result = 0;
    }
    sndxSpinUnlock(&D_5a8e0a0);
    return result;
}
