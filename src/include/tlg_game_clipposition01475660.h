/* src/include/tlg_game_clipposition01475660.h: a listed clip placed in time,
 * as FUN_013fa6f0 and its copies FUN_01475660, FUN_0148a400, FUN_0148b3d0 and
 * FUN_0148be90 hand it to their appliers. Every name here is derived. */
#ifndef TLG_GAME_CLIPPOSITION01475660_H
#define TLG_GAME_CLIPPOSITION01475660_H

#include "tlg_game_clipapply013f9e20.h"
#include "tlg_game_mover0059d4e0.h"

/* derived name: what is left of the time after its whole lengths when it
 * loops, after one length when it does not (src/game/wrap_time.cpp) */
float wrapTime(float time, float length, unsigned loops);

/* derived name: the played time brought into the span of the first and last
 * frames, 30 a second: wrapped when it loops, else held at the span's ends;
 * zero for a span without length (src/game/clip_time.cpp) */
float timeInSpan(float played, const unsigned &first, const unsigned &last, const unsigned &loops);

/* derived name: the position's frames, curves and time written, and the
 * frame the time falls on */
inline void setClipPosition(ClipPosition013fa6f0 *position, ClipFrames013fa6f0 *frames, u8 *curves,
                            float time)
{
    position->frames = frames;
    position->unknown8 = curves;
    position->at = ClipTime013fa6f0(time, time * 30.0f);
}

/* derived name: the clip's position at the played time; all zero for a clip
 * without frames */
inline void placeClip(ClipPosition013fa6f0 *position, const float *const &played,
                      Target0059d4e0 *const &clip)
{
    if (clip && clip->frames) {
        const float now = *played;
        const unsigned loops = clip->flags & 1;
        const int firstSet = clip->first;
        const unsigned first = firstSet < 0 ? 0 : firstSet;
        const int count = clip->frames->count;
        const int lastSet = clip->last;
        const unsigned last = lastSet < 0 ? count - 1 : lastSet;
        const float time = timeInSpan(now, first, last, loops);
        setClipPosition(position, clip->frames, clip->unknown120, time);
    } else {
        position->frames = 0;
        position->unknown8 = 0;
        position->at = ClipTime013fa6f0(0.0f, 0.0f);
    }
}

/* derived name: the key an applier's blends follow: the clip and its time */
inline u64 clipKey(const ClipEntry013fa6f0 &entry)
{
    return (u64)entry.clip + (u64)entry.time;
}

#endif
