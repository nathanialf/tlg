/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: a choice the matcher may come back to: the position in the
 * string and the node taken there */
struct HksMatchChoice {
    size_t position;
    HksPatternNode *node;
};

/* derived name: the match of a compiled pattern at one position of a
 * string, backtracking over the last choice taken: the position past the
 * match, -1 when there is none; a repetition's counts are left at zero */
static int matchAt(HksPattern *pattern, const char *s, size_t p, size_t length,
                   HksCapture *captures)
{
    const int anchoredEnd = pattern->flags & 2;
    HksPatternNode *node = pattern->root;
    HksMatchChoice choices[100];
    int depth = 0;
    int fail = 0;
    int retried = 0;
    for (;;) {
        switch (node->type) {
        case HKS_PATTERN_ANY:
            break;
        case HKS_PATTERN_CLASS: {
            const unsigned char c = s[p];
            fail = !(node->set[c >> 5] & (1u << (c & 31)));
            break;
        }
        case HKS_PATTERN_BALANCE: {
            const char open = node->balance[0];
            const char close = node->balance[1];
            if ((unsigned char)s[p] != open) {
                fail = 1;
                break;
            }
            int level = 1;
            while (++p < length) {
                const char c = s[p];
                if (c == close) {
                    if (--level == 0)
                        break;
                } else if (c == open) {
                    ++level;
                }
            }
            fail = level;
            break;
        }
        case HKS_PATTERN_END:
            fail = anchoredEnd && p != length;
            goto backtrack;
        case HKS_PATTERN_STAR:
        case HKS_PATTERN_PLUS:
            if (node->count == 0) {
                node->count = 1;
                choices[depth].node = node;
                choices[depth].position = p;
                ++depth;
            } else {
                ++node->count;
            }
            node = node->alt;
            continue;
        case HKS_PATTERN_LAZY:
            if (node->count == 0) {
                node->count = 1;
                choices[depth].position = p;
                choices[depth].node = node;
                ++depth;
            } else {
                choices[depth - 1].position = p;
                retried = 0;
            }
            node = node->next;
            continue;
        case HKS_PATTERN_OPTIONAL:
            choices[depth].position = p;
            choices[depth].node = node;
            ++depth;
            node = node->next;
            continue;
        case HKS_PATTERN_BACKREFERENCE: {
            const HksCapture &capture = captures[node->count - 1];
            const size_t size = (long)capture.end - capture.start;
            if (p + size > length || memcmp(s + capture.start, s + p, size) != 0) {
                fail = 1;
                goto backtrack;
            }
            p += size;
            node = node->next;
            continue;
        }
        case HKS_PATTERN_CAPTURE_OPEN: {
            HksCapture &capture = captures[node->count - 1];
            capture.start = p;
            capture.end = -1;
            node = node->next;
            continue;
        }
        case HKS_PATTERN_CAPTURE_CLOSE:
            captures[node->count - 1].end = p;
            node = node->next;
            continue;
        default:
            fail = (unsigned char)s[p] != node->type;
            break;
        }
        fail = fail || p == length;
        if (fail)
            goto backtrack;
        ++p;
        node = node->next;
        continue;
    backtrack:
        for (;;) {
            if (!fail || depth == 0)
                goto done;
            HksMatchChoice &choice = choices[depth - 1];
            HksPatternNode *taken = choice.node;
            switch (taken->type) {
            case HKS_PATTERN_STAR:
            case HKS_PATTERN_PLUS:
                /* one item fewer */
                node = taken->next;
                p = choice.position + taken->count - 1;
                if (taken->count == 1) {
                    taken->count = 0;
                    --depth;
                } else {
                    --taken->count;
                }
                break;
            case HKS_PATTERN_LAZY:
                if (retried) {
                    taken->count = 0;
                    --depth;
                    retried = 0;
                    continue;
                }
                node = taken->alt;
                p = choice.position;
                retried = 1;
                break;
            default:
                node = taken->alt;
                p = choice.position;
                --depth;
                break;
            }
            break;
        }
        fail = 0;
    }
done:
    if (fail)
        return -1;
    while (depth)
        choices[--depth].node->count = 0;
    return p;
}

/* derived name: the first match of a compiled pattern in a string from an
 * index on (at the index only when the pattern is anchored): whether there
 * is one, its first position and the position past it written */
// NONMATCHING: 102/293 aligned single-unit (1161 bytes against 1245, same 0x698 frame, every
// case's reads and writes the base's). Left: (1) the balance loop: the base folds the close
// test into `level == 1 && c == close` with `level += c == close ? -1 : c == open` (a cmove
// of -1 kept in r11), the draft keeps the `--level == 0` branch; (2) the base reloads the
// flags in the outer loop's latch (load PRE, the first pass reusing the anchor test's load),
// the draft at the head of every pass; (3) the backtrack tests 0x119/0x11a before 0x11b in
// the base; (4) register assignment follows (the base keeps the captures in r8 and the jump
// table in r9, rematerialised after memcmp; the retry flag on the stack).
int FUN_00dc2730(HksPattern *pattern, const char *s, long init, size_t length, long *start,
                 long *end, HksCapture *captures)
{
    const size_t limit = (pattern->flags & 1) ? init : 0x7fffffff;
    for (size_t p = init; p <= length && p <= limit; ++p) {
        const int e = matchAt(pattern, s, p, length, captures);
        if (e != -1) {
            *start = p;
            *end = e;
            return 1;
        }
    }
    return 0;
}

/* derived name: Lua's gmatch_aux, the iterator gmatch (FUN_00de2460)
 * returns ("gmatch_iterator"): its upvalues are the compiled pattern, the
 * position to match from, the string and, when the pattern has captures, a
 * userdata with room for them; the next match's captures (or the whole
 * match) pushed and the position moved past it (one past an empty match),
 * nil when there is none. The matcher (FUN_00dc2730) is defined in this
 * unit: the unit's FunctionAttrs makes its start and end nocapture, so the
 * locals are read once after the capture loop (round 1610E) */
int FUN_00de2870(lua_State *s) /* derived name */
{
    size_t length = 0;
    HksPattern *pattern =
        static_cast<HksPattern *>(userdataOf(indexToHksObjectFast(s, lua_upvalueindex(1))));
    long start = (int)FUN_00db6f40(s, indexToHksObjectFast(s, lua_upvalueindex(2)));
    const char *string = FUN_00db6b20(s, indexToHksObjectFast(s, lua_upvalueindex(3)), &length);
    HksCapture *captures = 0;
    if (pattern->captureCount)
        captures =
            static_cast<HksCapture *>(userdataOf(indexToHksObjectFast(s, lua_upvalueindex(4))));
    long end = 0;
    if (!FUN_00dc2730(pattern, string, start, length, &start, &end, captures)) {
        pushNil(s);
        return 1;
    }
    int n;
    if (captures) {
        hksi_luaL_checkstack(s, pattern->captureCount, "too many captures");
        for (int i = 0; i < pattern->captureCount; ++i) {
            if (captures[i].end == -1)
                pushInteger(s, captures[i].start + 1);
            else
                FUN_013aacc0(s, string + captures[i].start, captures[i].end - captures[i].start);
        }
        n = pattern->captureCount;
    } else {
        FUN_013aacc0(s, string + start, end - start);
        n = 1;
    }
    if (start == end)
        ++end;
    pushInteger(s, end);
    hksi_lua_replace(s, lua_upvalueindex(2));
    return n;
}
