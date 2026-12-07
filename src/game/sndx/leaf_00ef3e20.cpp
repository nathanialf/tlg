/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_cursor00ef8a70.h"
#include "tlg_libc.h"

/* derived names: the runtime's tokenizer (leaf_00ec3c00.cpp) and whether
 * the cursor's marker of the name is one it read past (called only here) */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);
bool FUN_00ef41a0(const Cursor00ef8a70 *cursor, const char *name);

extern const char D_15c3d96[]; /* "$" */
extern const char D_15251ec[]; /* "" */
extern const char D_15c3b7a[]; /* " \t" */

/* derived name: at most size - 1 characters of `from`, the copy ended by a
 * terminator (the last byte one in any case; leaf_00ec3630.cpp) */
static inline void copyString(char *to, const char *from, size_t size) /* derived name */
{
    if (size)
        to[size - 1] = 0;
    size_t n = size - 1;
    while (n && *from) {
        *to++ = *from++;
        --n;
    }
    if (n)
        *to = 0;
}

/* derived name: where a marker at `at` is heard: the step ahead, kept in
 * the loop when the marker is in it, and held within the sample */
static inline u32 heardAt(const Cursor00ef8a70 *cursor, u32 at) /* derived name */
{
    if (!cursor->step)
        return at;
    int heard = at + cursor->step;
    if (at < cursor->loopEnd && cursor->loopStart <= at) {
        const int span = cursor->loopEnd - cursor->loopStart;
        if (span > 0) {
            while (heard < (int)cursor->loopStart)
                heard += span;
            while ((int)cursor->loopEnd < heard)
                heard -= span;
        }
    }
    const int last = cursor->length - 1;
    return heard < 0 ? 0 : (last > heard ? heard : last);
}

/* derived name: whether the samples read (from `start` up to `position`)
 * pass a marker at `at`; at the sample's end without a loop the last one
 * counts too */
static inline bool passes(const Cursor00ef8a70 *cursor, u32 at) /* derived name */
{
    at = heardAt(cursor, at);
    if (at == cursor->position && cursor->position == cursor->length &&
        cursor->start < cursor->position && cursor->loopEnd <= cursor->loopStart)
        return true;
    return at < cursor->position && cursor->start <= at;
}

/* derived names: whether the samples the cursor read pass a marker. A read
 * that wrapped round the loop (its position before its start) is tested as
 * its two parts, -14 for a cursor without a loop. With a spec, its first
 * token (up to '$') names the marker to wait for and the rest the one to
 * test: `crossed` is set when the first is passed (or any marker, with no
 * first token) and the second is not; without one, the marker `index` (-3
 * the loop's end, -2 its start) sets it when passed. Returns 0. */
// NONMATCHING: 855 bytes for 888 (round 1540D, 3 compiles); every block and compare is the base's.
// Left: the stack guard's address (the base keeps it in r10, moved to rbx around the two recursive
// calls and loaded again on each return path, the return block last) and the spec path's second
// test (the base computes the 0 before `test cl, cl` and places the `crossed` store out of line)
int FUN_00ef3e20(const Cursor00ef8a70 *cursor, const char *spec, u32 index,
                 int *crossed) /* derived name */
{
    if (cursor->position < cursor->start) {
        if (cursor->loopEnd <= cursor->loopStart)
            return -14;
        Cursor00ef8a70 part = *cursor;
        part.start = cursor->start;
        part.position = cursor->loopEnd;
        int result = FUN_00ef3e20(&part, spec, index, crossed);
        if (result < 0)
            return result;
        part.start = cursor->loopStart;
        part.position = cursor->position;
        result = FUN_00ef3e20(&part, spec, index, crossed);
        return result < 0 ? result : 0;
    }
    if (spec) {
        char first[0x100];
        char second[0x100];
        const char *rest = FUN_00ed2db0(spec, first, sizeof(first), D_15c3d96, D_15c3b7a);
        if (!first[0])
            copyString(first, "", sizeof(first));
        FUN_00ed2db0(rest, second, sizeof(second), D_15251ec, D_15c3b7a);
        if (!second[0])
            copyString(second, "", sizeof(second));
        if (first[0] && !FUN_00ef41a0(cursor, first))
            return 0;
        bool passed = first[0] != 0;
        for (u32 i = 0; !passed && i < cursor->markerCount; ++i)
            passed = passes(cursor, cursor->markers[i].position);
        if (passed && !FUN_00ef41a0(cursor, second))
            *crossed = 1;
        return 0;
    }
    u32 at;
    if (index == (u32)-2) {
        if (cursor->loopEnd <= cursor->loopStart)
            return 0;
        at = cursor->loopStart;
    } else if (index == (u32)-3) {
        if (cursor->loopEnd <= cursor->loopStart)
            return 0;
        at = cursor->loopEnd;
    } else {
        if (index >= cursor->markerCount)
            return 0;
        at = cursor->markers[index].position;
    }
    if (passes(cursor, at))
        *crossed = 1;
    return 0;
}
