/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_record05a8e170.h"

extern const char D_15c4490[20]; /* "maxRandomGenerators" */
extern const char D_15c44a4[19]; /* "isUpdateSyncRender" */
extern const char D_14ccd6e[11]; /* "targetMode" */
extern const char D_15c44b7[15]; /* "sce_sndx_flush" */
extern const char D_15c44c6[16]; /* "sce_sndx_update" */
extern const char D_15c44d6[16]; /* "sce_sndx_render" */
extern const char D_15c44e6[26]; /* "Failed to create mutexes\n" */

int FUN_00f03510(int code, int, int line, const char *format, ...); /* derived name */
int FUN_00f059c0();                                                 /* derived name */

/* derived name: the generators' slots linked in a ring by their indices,
 * each after the last, slot 0 the head */
static inline void linkGenerators(Generator05a8e170 *generators, u32 count) /* derived name */
{
    for (u64 i = 1; i < count; ++i) {
        Generator05a8e170 &generator = generators[i];
        generator.prev = generators[0].prev;
        generator.next = 0;
        generators[generator.prev].next = i;
        generators[generator.next].prev = i;
    }
}

/* derived name: the runtime's record set up from the configuration in the
 * arena (FUN_00f059c0 shuts it down): its settings, its three mutexes, the
 * random generators' slots linked in a ring from slot 0 (between 2 and
 * 0xffff of them, 256 by default) and its two rings emptied; on the
 * measuring pass only the sizes are taken. A mutex that cannot be made is
 * reported (line 257) and the record shut down */
// NONMATCHING: 946/944, 61/233 (round 1348E, 4 compiles; equal blocks from the settings to the
// rings but for registers): the base reloads D_5a8e170 for the first mutex after storing the record
// into it (`mov r13, [rip+D_5a8e170]` at 0xf05754), where this build forwards the stored pointer
// (r12), and keeps the stack guard's address out of r13 (reloaded on each path); the report's
// second argument is left unset in the base (`mov edi, esi`), passed 0 here. Next: what stands
// between the store and the load in the base's IR (the mutexes made by a function of their own).
int FUN_00f05610(SndxArena *arena, void *config) /* derived name */
{
    u32 generatorCount;
    FUN_00ed3190(config, D_15c4490, 0x100, &generatorCount);
    generatorCount = generatorCount < 2 ? 2 : generatorCount > 0xffff ? 0xffff : generatorCount;
    u32 isUpdateSyncRender;
    FUN_00ed3190(config, D_15c44a4, 1, &isUpdateSyncRender);
    u32 targetMode;
    FUN_00ed3190(config, D_14ccd6e, 0, &targetMode);
    Generator05a8e170 *generators = 0;
    if (arena) {
        Record05a8e170 *record =
            static_cast<Record05a8e170 *>(sndxArenaTake(arena, sizeof(Record05a8e170)));
        if (arena->memory) {
            record->unknown10 = -1;
            record->unknown70 = 0;
            record->targetMode = targetMode;
            record->isUpdateSyncRender = isUpdateSyncRender;
            record->unknown17cc = 1;
            record->unknown17d0 = 0;
            record->unknown17d4 = 1;
            record->unknown17d8 = 0;
            D_5a8e170 = record;
        }
        if (arena->memory) {
            int result;
            if ((result = D_5a8e170->lock18.create(D_15c44b7)) < 0 ||
                (result = D_5a8e170->lock0.create(D_15c44c6)) < 0 ||
                (result = D_5a8e170->lock28.create(D_15c44d6)) < 0) {
                result = FUN_00f03510(result, 0, 257, D_15c44e6);
                if (arena->memory)
                    FUN_00f059c0();
                return result;
            }
        }
        generators = static_cast<Generator05a8e170 *>(
            sndxArenaTake(arena, generatorCount * sizeof(Generator05a8e170)));
    }
    Record05a8e170 *record = D_5a8e170;
    if (generators) {
        D_5a8e170->unknown17dc = 0;
        D_5a8e170->setGenerators(generators, generatorCount);
        linkGenerators(generators, generatorCount);
    }
    if (record) {
        record->waveforms[0].next = &record->waveforms[0];
        record->waveforms[0].prev = &record->waveforms[0];
        record->waveforms[0].owner = 0;
        record->waveforms[1].next = &record->waveforms[1];
        record->waveforms[1].prev = &record->waveforms[1];
        record->waveforms[1].owner = 0;
    }
    return 0;
}
