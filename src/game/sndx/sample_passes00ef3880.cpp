/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (docs/TARGETS.md) and matched before their translation unit is known. */
#include "tlg_sndx_sample00ef3880.h"

/* derived name: where a marker at `at` is heard: the step ahead, kept in
 * the loop when the marker is in it, and held within the sample
 * (leaf_00ef3e20.cpp, the step the cursor's there) */
static inline u32 heardAt(const Sample00ef3880 *sample, u32 at, int step) /* derived name */
{
    if (!step)
        return at;
    int heard = at + step;
    if (at < sample->loopEnd && sample->loopStart <= at) {
        const int span = sample->loopEnd - sample->loopStart;
        if (span > 0) {
            while (heard < (int)sample->loopStart)
                heard += span;
            while ((int)sample->loopEnd < heard)
                heard -= span;
        }
    }
    const int last = sample->length - 1;
    return heard < 0 ? 0 : (last > heard ? heard : last);
}

/* derived name: whether the samples from `from` up to `to` pass a marker at
 * `at`; at the sample's end without a loop the last one counts too. A unit
 * of its own: the base has no copy of it, and FUN_00ef3880's two loops test
 * the step inside (0xef3994, 0xef3cc4), not unswitched as the unit stage
 * leaves them when it sees this body: the link inlines it. */
bool passesMarker(const Sample00ef3880 *sample, u32 at, u32 from, u32 to,
                  int step) /* derived name */
{
    at = heardAt(sample, at, step);
    if (at == to && from < to && sample->length == to && sample->loopEnd <= sample->loopStart)
        return true;
    return at < to && from <= at;
}
