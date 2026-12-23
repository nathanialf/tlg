/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* derived names: what the segments' owner keeps beside each segment at
 * +0x50 (12 bytes, `lea r15, [r8+r8*2]` and a 4-byte scale): the two ints a
 * query of it carries (+0x0 at the query's +0x4, +0x4 at its +0x0) and
 * whether its query is left for later (+0x8) */
struct SegmentKey00afe0c0 { /* derived name */
    int unknown0;           /* +0x0 */
    int unknown4;           /* +0x4 */
    int deferred;           /* +0x8 */
};

/* derived names: one segment (the owner's array at +0x48, 0xb0 bytes each)
 * set from its two ends: emptied, the ends stored, and unless the query is
 * left for later, the world asked of it at once under its reader count and
 * what it found taken back (as FUN_00f51450 does for a batch). Called 37
 * times (FUN_0061af10, FUN_006373e0, ...) with the owner's +0x48 and +0x50. */
// NONMATCHING: 1014 bytes for 998, the rest as the base (round 1417C, 2 compiles): the segment's
// address is CSE'd with reset()'s `this` before inlining (Early CSE), so the first end's copy (a
// memcpy, which CodeGenPrepare does not sink) keeps `lea rdi, [rbx+r13]` live across the release
// and spills it (frame 0x108); the base stores it through [rbx+r13] (frame 0xf8). Indexing the
// array again in each statement gives the same IR
void FUN_00afe0c0(Member013455b0 *segments, SegmentKey00afe0c0 *keys, const Float4A &start,
                  const Float4A &end, int index, int deferred)
{
    Member013455b0 &segment = segments[index];
    segment.reset();
    segment.rotation0 = start;
    segment.rotation10 = end;
    keys[index].deferred = deferred;
    if (deferred == 0) {
        Object01345900 query;
        query.unknown0 = keys[index].unknown4;
        query.unknown4 = keys[index].unknown0;
        query.member10.rotation0 = start;
        query.member10.rotation10 = end;
        CommandQueue05938c40 *scene = D_5938c40->queue;
        FUN_01331c10(&scene->readers);
        scene->query(&query);
        __sync_fetch_and_sub(&scene->readers.count, 1);
        segment.takeResult(query.member10);
    }
}
