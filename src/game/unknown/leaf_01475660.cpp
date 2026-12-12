/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_libc.h"

// NONMATCHING: 46/120 at 468 bytes against 468 in a probe module with leaf_01474cc0.cpp
// (single-unit 474: the applier must be defined in the module, cookbook 17222). The loop's
// offset starts at 8 (base 0: the clip at [entries + i + 8]); IR moved by hand gives the
// base's 0 only when an indexed offset-0 GEP precedes the clip's in the loop header with
// three GEPs (round 948S notes); then registers, the before arm's branch order, and the
// after arm's `+ begin`, which InstCombine cancels here and the base keeps.
// Round 1681E (the base's arms read, 1 compile): in each arm the base keeps the
// cycles as a select in the arm's first block (`vmovss xmm4, 1.0; test esi, esi;
// je; vdivss xmm4`: the select's diamond with the quotient sunk into it) and then
// a BRANCH on the same flag around floorf (`test esi, esi; je` at 0x1475754 and
// 0x147579b): the floor is conditional in the IR, the quotient's choice is not,
// and `after` has two users (so the `+ begin` is not cancelled: a leaf for
// Reassociate). Excluded: `if (loops) time = ...floorf(cycles)...; else time =
// begin;` under the same ternary for cycles (19/120: the choice folds into the
// branch and the 1.0 goes). Open: what keeps the choice out of the branch at the
// unit stage (two values of the flag that meet only at the link).
/* derived name: FUN_013fa6f0's copy over leaf_01474cc0.cpp's applier: each clip of
 * the list at its time, the time brought into the clip's span (wrapped when
 * it loops, else held at its ends), handed to the applier with the weight; a
 * clip without frames is handed as all zero */
void FUN_01475660(ClipBlockOwner01474cc0 *owner, const ClipList013fa6f0 *clips,
                  float weight) /* derived name */
{
    const int count = clips->count;
    for (int i = 0; i < count; ++i) {
        ClipPosition013fa6f0 position;
        const ClipEntry013fa6f0 &entry = clips->entries[i];
        Target0059d4e0 *clip = entry.clip;
        if (clip && clip->frames) {
            ClipFrames013fa6f0 *frames = clip->frames;
            const int firstSet = clip->first;
            const int lastFrame = frames->count - 1;
            const int lastSet = clip->last;
            const float now = *entry.time;
            unsigned first = firstSet < 0 ? 0 : firstSet;
            unsigned last = lastSet < 0 ? lastFrame : lastSet;
            const float from = (float)first; /* derived name */
            const float to = (float)last;    /* derived name */
            float length = (to - from) * (1.0f / 30.0f);
            float time = 0.0f;
            if (length != 0.0f) {
                const unsigned loops = clip->flags & 1;
                float begin = from * (1.0f / 30.0f);
                float end = to * (1.0f / 30.0f);
                if (end > now) {
                    if (begin > now) {
                        float before = begin - now;
                        float cycles = loops ? before / length : 1.0f;
                        float wrapped = end + (floorf(cycles) * length - before);
                        time = loops ? wrapped : begin;
                    } else {
                        time = now;
                    }
                } else {
                    float after = now - begin;
                    float cycles = loops ? after / length : 1.0f;
                    float wrapped = (after - floorf(cycles) * length) + begin;
                    time = loops ? wrapped : end;
                }
            }
            position.frames = frames;
            position.unknown8 = clip->unknown120;
            position.time = time;
            position.frame = time * 30.0f;
        } else {
            position.frames = 0;
            position.unknown8 = 0;
            position.time = 0.0f;
            position.frame = 0.0f;
        }
        FUN_01474cc0(owner, 1, (u64)entry.time + (u64)entry.clip, &position, weight);
    }
}
