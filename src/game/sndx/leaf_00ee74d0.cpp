/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

extern s32 D_5a8e0a0; /* the players' lock */

static const u32 kMaxCount = 1024; /* derived name: 0xee75a2 */

/* derived name: a count of the configuration held to 1 to kMaxCount
 * (0xee75bd, 0xee75ea, 0xee7618, 0xee763c) */
static inline u32 clampCount(u32 count) /* derived name */
{
    return count < 1 ? 1 : (count > kMaxCount ? kMaxCount : count);
}

/* derived name: the players' memory laid out (slot 9, the word at 0x57ad8a8):
 * the bus's record, the players, each one's tracks, the nodes and the ramps,
 * as many as the configuration names; on the pass with memory every list is
 * started and the nodes and the ramps are put on their free lists. The
 * players, the size of one and their count are given back where asked for. The
 * types of the last three are inferred from the stores alone (0xee7a33,
 * 0xee7a3b, 0xee7a4a): no direct caller was found. */
int FUN_00ee74d0(SndxArena *arena, void *config, Player00ef0800 **playersOut, u64 *playerSize,
                 u32 *playerCount) /* derived name */
{
    u32 transitionCount;
    u32 grainCount;
    u32 trackCount;
    u32 faderCount;
    Bus05a8e0a8 *bus;
    Player00ef0800 *players;
    Track00ef0050 *tracks;
    Node00ef0050 *nodes;
    Ramp00ef0280 *ramps;
    u32 i;
    sndxSpinLock(&D_5a8e0a0);
    FUN_00ed3190(config, "maxTransitions", 8, &transitionCount);
    transitionCount = clampCount(transitionCount);
    FUN_00ed3190(config, "maxTransitionTrakcs", 16, &trackCount);
    trackCount = clampCount(trackCount);
    FUN_00ed3190(config, "maxTransitionGrains", transitionCount * trackCount * 2, &grainCount);
    grainCount = clampCount(grainCount);
    FUN_00ed3190(config, "maxTransitionFaders", transitionCount * trackCount * 8, &faderCount);
    faderCount = clampCount(faderCount);
    bus = static_cast<Bus05a8e0a8 *>(sndxArenaTake(arena, sizeof(Bus05a8e0a8)));
    players = static_cast<Player00ef0800 *>(
        sndxArenaTake(arena, sizeof(Player00ef0800) * transitionCount));
    tracks = static_cast<Track00ef0050 *>(
        sndxArenaTake(arena, sizeof(Track00ef0050) * trackCount * transitionCount));
    nodes = static_cast<Node00ef0050 *>(sndxArenaTake(arena, sizeof(Node00ef0050) * grainCount));
    ramps = static_cast<Ramp00ef0280 *>(sndxArenaTake(arena, sizeof(Ramp00ef0280) * faderCount));
    if (bus) {
        bus->playerCount = transitionCount;
        bus->trackCount = trackCount;
        bus->nodeCount = grainCount;
        bus->rampCount = faderCount;
        linkInit(&bus->players);
        bus->players.player = 0;
        linkInit(&bus->freeNodes);
        bus->freeNodes.node = 0;
        linkInit(&bus->freeRamps);
        bus->freeRamps.ramp = 0;
        for (i = 0; i < transitionCount; ++i) {
            Player00ef0800 *player = &players[i];
            player->tracks = &tracks[i * trackCount];
            linkInit(&player->link);
            player->link.player = player;
            linkInit(&player->nodes);
            player->nodes.node = 0;
            linkInit(&player->ramps);
            player->ramps.ramp = 0;
        }
        for (i = 0; i < grainCount; ++i) {
            Node00ef0050 *node = &nodes[i];
            linkInit(&node->link);
            node->link.node = node;
            linkInsert(&bus->freeNodes, &node->link);
        }
        for (i = 0; i < faderCount; ++i) {
            Ramp00ef0280 *ramp = &ramps[i];
            linkInit(&ramp->link);
            ramp->link.ramp = ramp;
            linkInit(&ramp->children);
            ramp->children.ramp = 0;
            linkInsert(&bus->freeRamps, &ramp->link);
        }
        D_5a8e0a8 = bus;
    }
    if (playersOut)
        *playersOut = players;
    if (playerSize)
        *playerSize = sizeof(Player00ef0800);
    if (playerCount)
        *playerCount = transitionCount;
    sndxSpinUnlock(&D_5a8e0a0);
    return 0;
}
