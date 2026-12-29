/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_entry00588100.h"
#include "tlg_game_name.h"
#include "tlg_game_readlock.h"

/* derived name: a marker and the clip it stands in: 16 bytes the callers empty in one store
 * (0xf375a2), both references exchanged in (0xf53d96, 0xf53e46) */
struct MarkerHit00f53bc0 {
    AtomicRef0045c470<Object016b7c98> marker; /* +0x0 */
    AtomicRef0045c470<AnimationClip> clip;    /* +0x8 */
};

// NONMATCHING: 822 bytes for 822, 155 of the base's 225 instructions aligned, the first 21 in place (round
// 3036F). Left: the base keeps the entry's address (0xf53c38) and extends the marker's index (0xf53c40);
// it tests the loop bit twice in each arm of the wrap, around the divide and around the rounding
// (0xf53ce4, 0xf53cec, 0xf53d14, 0xf53d1c), where the two tests are one here.
/* derived name: the first clip of the list that holds a marker of the name at the clip's time: the
 * time wrapped into the clip's frames (kept at an end where the clip does not loop), then tested
 * against the marker's own frames. The markers are read under the clip's lock. Returns 1 with the
 * marker and its clip in `hit`, else 0 (the callers hand three lists of one object in turn, 0xf375b2,
 * 0xf375d3, 0xf375f4) */
int FUN_00f53bc0(MarkerHit00f53bc0 &hit, const Array05943280<Entry00588100> &entries,
                 const Name &name)
{
    const unsigned count = entries.size();
    for (unsigned i = 0; i < count; ++i) {
        AnimationClip *clip = static_cast<AnimationClip *>(entries.at(i).object.get());
        FUN_01331c10(&clip->lock);
        Object016b7c98 *found = 0;
        const unsigned markers = clip->AnimationMarker.size();
        for (unsigned k = 0; k < markers; ++k) {
            Object016b7c98 *marker = static_cast<Object016b7c98 *>(clip->AnimationMarker[k].get());
            if (marker->marker == name) {
                const float now = *static_cast<const float *>(entries.at(i).key);
                const bool loops = clip->flags & 1;
                const unsigned firstFrame = clip->startFrame < 0 ? 0 : clip->startFrame;
                const unsigned frames = clip->dataBind.get() ? clip->dataBind.get()->frames - 1 : 0;
                const unsigned lastFrame = clip->endFrame < 0 ? frames : clip->endFrame;
                const float first = firstFrame;
                const float last = lastFrame;
                const float span = (last - first) * (1.0f / 30.0f);
                float time = 0;
                if (span != 0) {
                    const float start = first * (1.0f / 30.0f);
                    const float end = last * (1.0f / 30.0f);
                    if (end > now) {
                        time = now;
                        if (start > now) {
                            float over = start - now;
                            over -= (loops ? floorf(over / span) : 1.0f) * span;
                            time = loops ? end - over : start;
                        }
                    } else {
                        float over = now - start;
                        over -= (loops ? floorf(over / span) : 1.0f) * span;
                        time = loops ? over + start : end;
                    }
                }
                const float frame = time * 30.0f;
                if (marker->startFrame <= frame && frame < marker->endFrame)
                    found = marker;
                break;
            }
        }
        __sync_fetch_and_sub(&clip->lock.count, 1);
        if (found) {
            hit.marker.set(found);
            hit.clip.set(static_cast<AnimationClip *>(entries.at(i).object.get()));
            return 1;
        }
    }
    return 0;
}
