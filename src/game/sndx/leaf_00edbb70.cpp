/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

extern const char D_15c2e27[];
extern const char D_15c2e31[];

/* derived names: the operations of the six kinds of player */
extern const PlayerOps00edd500 D_57ad918;
extern const PlayerOps00edd500 D_57ad7b0;
extern const PlayerOps00edd500 D_57ad6c0;
extern const PlayerOps00edd500 D_57ad8a0;
extern const PlayerOps00edd500 D_57ad738;
extern const PlayerOps00edd500 D_57ad828;

extern const PlayerOps00edd500 *const D_16bec10[] = {
    /* derived name */
    &D_57ad918, &D_57ad7b0, &D_57ad6c0, &D_57ad8a0, &D_57ad738, &D_57ad828,
};

static const u32 kPlayerKinds = sizeof(D_16bec10) / sizeof(D_16bec10[0]); /* derived name */
static const u32 kMaxRamps = 0x400;                                       /* derived name */

/* derived name: a link alone in its list (0xedbd53, 0xedbda1, 0xedbe47, 0xedbedb) */
template <class Link> static inline void linkInit(Link *link) /* derived name */
{
    link->next = link;
    link->prev = link;
}

/* derived names: "PLYR"'s initialize (leaf_00f05a70.cpp): the runtime's state
 * from the arena, a pool for each kind of player filled by that kind's own
 * initialize, every player of it put on the pool's free list, then the ramps
 * put on theirs, their count from the configuration (at least 1, at most
 * 1024); returns 0, or what a kind's initialize failed with. With no arena,
 * or one that only measures, nothing is filled */
/* NONMATCHING: 1252 of 997 bytes, 103 of 257 instructions aligned (in a module of
 * the folder's units). The base tests the pools inside the walk over the kinds
 * (0xedbd1f) and loads the next kind at its end (0xedbe22); here the walk is
 * made twice, by that test, and loads the kind at its head. */
int FUN_00edbb70(SndxArena *arena, void *config) /* derived name */
{
    u32 rampCount;
    FUN_00ed3190(config, D_15c2e27, 256, &rampCount);
    FUN_00ed3190(config, D_15c2e31, rampCount, &rampCount);
    rampCount = rampCount != 0 ? (rampCount <= kMaxRamps ? rampCount : kMaxRamps) : 1;

    void *state = sndxArenaTake(arena, sizeof(RampPool00eddac0));
    if (state)
        D_5a8e010 = static_cast<RampPool00eddac0 *>(state);

    u32 poolCount = 0;
    for (u32 i = 0; i < kPlayerKinds; ++i) {
        const u32 needed = D_16bec10[i]->kind + 1;
        if (poolCount < needed)
            poolCount = needed;
    }
    PlayerPool00edc860 *pools = static_cast<PlayerPool00edc860 *>(
        sndxArenaTake(arena, poolCount * sizeof(PlayerPool00edc860)));

    for (u32 i = 0; i < kPlayerKinds; ++i) {
        const PlayerOps00edd500 *ops = D_16bec10[i];
        void *players;
        u64 stride;
        u32 count;
        const int result = ops->initialize(arena, config, &players, &stride, &count);
        if (result < 0)
            return result;
        if (pools) {
            PlayerPool00edc860 *pool = &pools[ops->kind];
            pool->players = players;
            pool->stride = stride;
            pool->count = count;
            pool->ops = ops;
            linkInit(&pool->free);
            pool->free.player = 0;
            for (u32 j = 0; j < count; ++j) {
                Player00edd500 *player =
                    reinterpret_cast<Player00edd500 *>(static_cast<u8 *>(players) + j * stride);
                linkInit(&player->link);
                player->link.player = player;
                linkInit(&player->sibling);
                player->sibling.player = player;
                linkInit(&player->children);
                player->children.player = 0;
                linkInit(&player->ramps);
                player->ramps.ramp = 0;
                linkInit(&player->unknown70);
                player->unknown70.player = 0;
                linkInsert(&pool->free, &player->link);
            }
        }
    }
    if (pools) {
        linkInit(&D_5a8e010->players);
        D_5a8e010->players.player = 0;
        D_5a8e010->pools = pools;
        D_5a8e010->poolCount = poolCount;
    }

    Ramp00eddac0 *ramps =
        static_cast<Ramp00eddac0 *>(sndxArenaTake(arena, rampCount * sizeof(Ramp00eddac0)));
    if (ramps) {
        RampPool00eddac0 *pool = D_5a8e010;
        linkInit(&pool->free);
        pool->free.ramp = 0;
        for (u32 i = 0; i < rampCount; ++i) {
            Ramp00eddac0 *ramp = &ramps[i];
            linkInit(&ramp->link);
            ramp->link.ramp = ramp;
            linkInsert(&pool->free, &ramp->link);
        }
    }
    return 0;
}
