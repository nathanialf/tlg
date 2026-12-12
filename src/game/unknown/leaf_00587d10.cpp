/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_bhvnode.h"

/* derived names: the clip a query reads (its +0x24 picks the clip's entry in
 * FUN_00587130's table at +0x100), its last frame at +0x94 */
struct Clip00587d10 { /* derived name */
    u8 unknown0[0x94];
    unsigned lastFrame; /* +0x94 */
};

/* derived names: the query FUN_00587130 hands on: two times (+0x0, +0x8),
 * the clip at +0x10, the track of its markers at +0x20, the flags at +0x28
 * (bit 3: nothing is collected) */
struct Query00587d10 { /* derived name */
    float from;        /* +0x0 */
    u8 unknown4[4];
    float to; /* +0x8 */
    u8 unknownc[4];
    Clip00587d10 *clip; /* +0x10 */
    void *unknown18;
    AnimationClip *track; /* +0x20 */
    u32 flags;            /* +0x28 */
};

/* derived name: the frame of a time, at 30 frames a second */
static inline unsigned frameOf(float time)
{
    return floorf(time * 30.0f + 0.00001f);
}

/* derived name: whether the frames from `from` to `to` meet the marker's
 * from `start` to `end`; either span runs past the clip's last frame
 * back to the first when its start is after its end */
static inline int overlaps(unsigned from, unsigned to, unsigned start, unsigned end)
{
    const bool forward = from <= to;
    if (start > end) {
        if (!forward)
            return true;
        return end >= from || to >= start;
    }
    if (forward)
        return end >= from && to >= start;
    return to >= start || end >= from;
}

/* the name whose markers are never collected (FUN_00beba70 and FUN_00c11cf0
 * read its neighbours D_594996c and D_5949970) */
extern Name D_5949974;

/* derived name: the markers of the query's track whose frames meet the
 * query's (each time, and each a frame's step later for a marker with bit
 * 2), collected once each into `markers`, except the empty ones, those
 * named D_5949974, those whose name starts "sm_" or "tm_" and, for the
 * hidden query (`mode` 1 without `current`), those with bit 1. Called by
 * FUN_00587130. */
// NONMATCHING: 108/258 in a mini with func_00c14bc0.cpp, 1001 bytes vs 1006 (6 compiles): blocks,
// calls, frames and the bounds' order are the base's. Left: the arguments' registers (mode/current
// in r13/r12, the clip r15 for r14 from the entry), the hidden test's bool in r9 against r13 here,
// to/stop in ecx/eax swapped, the wrapped case's or (A) zero-extended alone where the base joins it
// with the forward case's and (one movzx), &references in r15 for the copy's raise here against
// the release in the base, and the stack guard reloaded on each exit in the base
void FUN_00587d10(Array05943280<Ref00503fb0<Object016b7c98>> *markers, Query00587d10 *query,
                  int mode, int current) /* derived name */
{
    if (!query || !query->clip || (query->flags & 8))
        return;
    Clip00587d10 *clip = query->clip;
    AnimationClip *track = query->track;
    ReadLock01331c10 *lock = &track->lock;
    FUN_01331c10(lock);
    const float step = D_5938c40->unknown19c;
    unsigned from[2], to[2];
    from[0] = frameOf(query->from);
    to[0] = frameOf(query->to);
    from[1] = frameOf(query->from + step);
    to[1] = frameOf(query->to + step);
    const bool hidden = mode == 1 && current == 0;
    const Ref00503fb0<Object016b7c98> *const end = track->AnimationMarker.end();
    for (const Ref00503fb0<Object016b7c98> *k = track->AnimationMarker.begin(); k != end; ++k) {
        Object016b7c98 *marker = k->get();
        if (!marker->marker.index || marker->marker == D_5949974)
            continue;
        if (hidden && (marker->flags & 2))
            continue;
        const unsigned tag =
            *reinterpret_cast<const unsigned *>(marker->marker.string()) & 0xffffff;
        if (tag == 0x5f6d73 || tag == 0x5f6d74)
            continue;
        const unsigned side = (marker->flags >> 2) & 1;
        const unsigned last = clip->lastFrame;
        const unsigned final = to[side];
        const unsigned first = from[side];
        const unsigned start = marker->startFrame;
        const unsigned stop = marker->endFrame == unsigned(-1) ? last : marker->endFrame;
        if (final > last || first > last || start > last || stop > last)
            continue;
        if (!overlaps(first, final, start, stop))
            continue;
        const Ref00503fb0<Object016b7c98> reference(marker);
        if (!markers->contains(reference))
            markers->add(reference);
    }
    __sync_fetch_and_sub(&lock->count, 1);
}
