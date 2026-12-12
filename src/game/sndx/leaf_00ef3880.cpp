/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (docs/TARGETS.md) and matched before their translation unit is known. */
#include "tlg_sndx_sample00ef3880.h"
#include "tlg_libc.h"

/* derived names: the runtime's tokenizer (leaf_00ed2db0.cpp) and whether a
 * text fits a pattern (leaf_00ed1fc0.cpp) */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);
bool FUN_00ed1fc0(const char *text, const char *pattern);

extern const char D_15c3d20[]; /* ",|" */
extern const char D_15c3d23[]; /* "~" */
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

/* derived name: whether two strings are the same (leaf_00ed3380.cpp) */
static inline bool sameString(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

/* derived name: the sample's markers, null when it has none */
static inline const Marker00ef3e20 *markersOf(const Sample00ef3880 *sample) /* derived name */
{
    return sample->markerOffset
               ? reinterpret_cast<const Marker00ef3e20 *>(sample->bank->data + sample->markerOffset)
               : 0;
}

/* derived name: a marker's name, "" for a marker without one */
static inline const char *nameOf(const Marker00ef3e20 *marker) /* derived name */
{
    return marker->name ? reinterpret_cast<const char *>(&marker->name) + marker->name : D_15251ec;
}

/* derived name: the marker of a name, -1 when the sample has none */
static inline int findMarker(const Sample00ef3880 *sample, const char *name) /* derived name */
{
    const Marker00ef3e20 *markers = markersOf(sample);
    for (u32 i = 0; i < sample->markerCount; ++i)
        if (sameString(nameOf(&markers[i]), name))
            return i;
    return -1;
}

/* derived name: whether the samples pass a marker of a range "first~last"
 * of marker names (both must be the sample's) */
static inline bool passesRange(const Sample00ef3880 *sample, const char *range, u32 from, u32 to,
                               int step) /* derived name */
{
    char first[0x100];
    char second[0x100];
    const char *rest = FUN_00ed2db0(range, first, sizeof(first), D_15c3d23, D_15c3b7a);
    if (!first[0])
        copyString(first, "", sizeof(first));
    FUN_00ed2db0(rest, second, sizeof(second), D_15251ec, D_15c3b7a);
    if (!second[0])
        copyString(second, "", sizeof(second));
    const int a = findMarker(sample, first);
    if (a < 0)
        return false;
    const int b = findMarker(sample, second);
    if (b < 0)
        return false;
    const Marker00ef3e20 *markers = markersOf(sample);
    for (u32 i = a; i <= (u32)b && i < sample->markerCount; ++i)
        if (passesMarker(sample, markers[i].position, from, to, step))
            return true;
    return false;
}

/* derived name: whether the samples from `from` up to `to` (a marker heard
 * `step` ahead) pass one of the markers a list names: its items parted by
 * ',' or '|', each a pattern for the markers' names or, with a '~', a range
 * of two markers. Called from FUN_00ef08f0. */
// NONMATCHING: 1403 bytes for 1429, 367 instructions for 367, in the mini leaf_00ef3880.cpp +
// sample_passes00ef3880.cpp (round 1772S, 3 compiles; single-unit with passesMarker inline here: 1669
// bytes, the names loop unswitched on the step, which the base's is not: 0xef3994). The frame (0x328),
// the three buffers' places, every call and both marker loops are the base's. Left, in the function's
// order: (1) `from` is in r12d and `to` in ebx / r10d in the base (0xef38a2, 0xef38ab), swapped here,
// and the base stores `to` at [rbp-0x34c] before the first test of the list (0xef3902), here it is
// stored in the range's arm; (2) the '~' search: the base's loop is rotated (its guard `test cl, cl`
// at 0xef392e stands after `lea rbx, [" \t"]`, the address the range's two tokenizer calls pass, set
// at the top of every item, 0xef3927; the loop tests '~' first and the next character at its foot),
// here the guard and the foot's test are one block and the address is loaded in the range's arm: what
// puts that address above the search is not found (tried: the search as a pointer-returning inline
// and as a flag in the body: the same code). The names' arm then follows the search in the base and
// the range's arm comes after it (0xef3ab0); here the range's arm is first.
bool FUN_00ef3880(const Sample00ef3880 *sample, const char *list, u32 from, u32 to,
                  int step) /* derived name */
{
    char item[0x100];
    const char *rest = FUN_00ed2db0(list, item, sizeof(item), D_15c3d20, D_15c3b7a);
    if (!item[0])
        copyString(item, "", sizeof(item));
    while (*rest || item[0]) {
        bool range = false;
        for (const char *p = item; *p; ++p) {
            if (*p == '~') {
                range = true;
                break;
            }
        }
        if (range) {
            if (passesRange(sample, item, from, to, step))
                return true;
        } else {
            const Marker00ef3e20 *markers = markersOf(sample);
            const u32 count = sample->markerCount;
            for (u32 i = 0; i < count; ++i)
                if (passesMarker(sample, markers[i].position, from, to, step) &&
                    FUN_00ed1fc0(nameOf(&markers[i]), item))
                    return true;
        }
        rest = FUN_00ed2db0(rest, item, sizeof(item), D_15c3d20, D_15c3b7a);
        if (!item[0])
            copyString(item, "", sizeof(item));
    }
    return false;
}
