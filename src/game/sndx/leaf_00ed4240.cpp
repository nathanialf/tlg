/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sndx_speakers00f0cdd0.h"

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name */

/* derived name: whether a place stands at `angle` (0xf03850 and 0xf03890);
 * no address of its own, the link inlines it */
bool hasAngle(const SpeakerPlace00f035f0 *places, u32 count, f32 angle) /* derived name */
{
    for (u32 i = 0; i < count; i++) {
        if (places[i].angle == angle)
            return true;
    }
    return false;
}

/* derived name: the speakers first to last (inclusive) sorted by angle, in
 * place (FUN_00f035f0 sorts a local array of them from 0) */
void FUN_00ed4240(Speaker00f0cdd0 *entries, int first, int last) /* derived name */
{
    int j = last;
    int i = first;
    Speaker00f0cdd0 pivot;
    FUN_00ed1a40(&pivot, &entries[(first + last) / 2], sizeof(Speaker00f0cdd0));
    do {
        while (entries[i].angle < pivot.angle)
            i++;
        while (pivot.angle < entries[j].angle)
            j--;
        if (i <= j) {
            Speaker00f0cdd0 swap;
            FUN_00ed1a40(&swap, &entries[i], sizeof(Speaker00f0cdd0));
            FUN_00ed1a40(&entries[i], &entries[j], sizeof(Speaker00f0cdd0));
            FUN_00ed1a40(&entries[j], &swap, sizeof(Speaker00f0cdd0));
            i++;
            j--;
        }
    } while (i <= j);
    if (first < j)
        FUN_00ed4240(entries, first, j);
    if (i < last)
        FUN_00ed4240(entries, i, last);
}

/* derived name: the first `count` speakers sorted by angle (0xf03949 to
 * 0xf0395e); no address of its own, the link inlines it */
void sortSpeakers(Speaker00f0cdd0 *entries, u32 count) /* derived name */
{
    if (count)
        FUN_00ed4240(entries, 0, count - 1);
}
