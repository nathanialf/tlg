/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: a text copied in and split at its spaces: the copy, then
 * the words' starts, at most 32, and their count (the base's frame: the
 * copy at rbp-0x520, the starts from rbp-0x120, the count at rbp-0x20); the
 * starts and the count are cleared when it is made */
struct Words00e6cea0 { /* derived name */

    Words00e6cea0() : words(), count(0) {}

    /* the text copied in and split in place at its spaces (each space made
     * a terminator) */
    void split(const char *text) /* derived name */
    {
        strcpy(buffer, text);
        char *p = buffer;
        while (*p) {
            if (*p == ' ') {
                *p++ = 0;
                continue;
            }
            words[count++] = p;
            while (*p && *p != ' ')
                ++p;
            if (count == 32)
                break;
        }
        *p = 0;
    }

    char buffer[0x400];
    char *words[32]; /* +0x400 */
    int count;       /* +0x500 */
};

/* derived names: a script C function: the node the first argument holds
 * moved to the point its second, a text of three numbers parted by spaces,
 * gives (FUN_00c57c10, w 1). Returns 0 (no results). */
// NONMATCHING: 577 bytes for 695 in a mini with func_00503fb0.cpp (round 1485E, 3 compiles; single-unit the
// type walk is a call): the base clears the words a second time on the path with no second argument (the
// clearing jump-threaded into both ways, here once after the join) and scans a word with its two tests apart,
// the exits carrying the character (0 or ' ') to the outer loop's test; here the tests are folded into `(c |
// 0x20) != 0x20` and the outer loop reloads. The words' block placed after the copy (one frame object, the
// clearing not realigned: 0x20-byte `vmovups` as the base) is the base's frame.
int FUN_00e6cea0(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    HksObject *value = state->base + 1;
    const char *text = value < state->top ? FUN_00db6b20(state, value, 0) : 0;
    Words00e6cea0 words;
    if (!text)
        return 0;
    words.split(text);
    if (words.count < 3)
        return 0;
    const float x = atof(words.words[0]);
    const float y = atof(words.words[1]);
    const float z = atof(words.words[2]);
    const Float4A point(x, y, z, 1.0f);
    FUN_00c57c10(static_cast<Object016b85e0 *>(object), &point);
    return 0;
}
