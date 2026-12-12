/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* lua_newuserdata (leaf_00dba890.cpp) */
void *FUN_00dba890(lua_State *state, unsigned long size);

/* derived names: the letters of the character classes ('%a' and its
 * complement '%A', and so on), the node kind of each (0x101 to 0x10a the
 * classes, 0x10b to 0x114 their complements) and each kind's set of 256
 * bits */
static const char classNames[20] = {'a', 'A', 'c', 'C', 'd', 'D', 'l', 'L', 'p', 'P',
                                    's', 'S', 'u', 'U', 'w', 'W', 'x', 'X', 'z', 'Z'};
extern const short D_151f1b0[20];
extern const u32 *const D_16bcf00[20];

/* derived name: where a class letter is among the names: 20 when it is not
 * one of them */
static inline int classIndex(char c)
{
    int i;
    for (i = 0; i < 20; ++i) {
        if (classNames[i] == c)
            break;
    }
    return i;
}

/* derived name: a character added to a set */
static inline void addChar(u32 *set, long c)
{
    set[c >> 5] |= 1 << (c & 31);
}

/* derived name: the characters from first to last added to a set */
static inline void addRange(u32 *set, int first, int last)
{
    for (int i = first; i <= last; ++i)
        addChar(set, i);
}

/* derived name: a pattern of the string library compiled into nodes, in the
 * memory given when it is large enough (0x28 bytes a character and 0xa8
 * more), else in a new userdata; null when the pattern is malformed. The
 * head node holds the flags ('^' first: 1; '$' last: 2) and the count of
 * captures. A plain pattern takes every character as itself. `link` is
 * where the next node is stored (the last node's next), `otherLink` a second
 * place for it (the alternative of an optional item); a repetition ('*',
 * '-', '+', '?') is put in front of the single item before it. */
// NONMATCHING: 2696 bytes against 2751 (round 1766F, single unit, 6 compiles; 662 instructions
// against 686, the same 0x88 frame, the same jump table, both letter chains, the range loops with
// the base's 64-bit counter). What remains, in the function's order: (1) the base keeps `plain`
// in r14d and spilled at [rbp-0x94] (reloaded after a set), the head's flags address at
// [rbp-0xa8] and the set's negation address at [rbp-0xa0]; (2) the loop's first block is the
// switch at 0xdc1d50 with the one exit test at the bottom (0xdc26a0); this compile enters the
// loop by a jump to a header laid out last (with '?' leaving by `continue`, compile 5, the layout
// was the base's but the link's address was sunk into the common end, where the base computes
// `lea r12, [rsi + 0x10]` in every case); (3) the back reference's walk tests the kind 0x11f before
// 0x11e (0xdc1e82), this compile 0x11e first whatever the source order (two cases of one switch
// to the compiler); (4) in a set the base tests '-' before `first != -1` and goes from a '-' with
// no first character straight to the plain character (0xdc2346 to 0xdc2530), this compile tests
// `first != -1` first (the two conditions merged). The two tables are declared extern here (the
// base reaches both with a direct lea: their data rows are the supervisor's config).
HksPattern *FUN_00dc1c70(lua_State *state, const char *pattern, size_t length, int plain,
                         void *memory)
{
    HksPatternNode *open[10];
    const size_t size = length * sizeof(HksPatternNode) + 0xa8;
    if (!memory || size > 0x828)
        memory = FUN_00dba890(state, size);
    HksPattern *head = static_cast<HksPattern *>(memory);
    const char *p = pattern;
    const char *end = pattern + length;
    head->type = HKS_PATTERN_HEAD;
    head->count = 0;
    head->set = 0;
    head->next = 0;
    head->alt = 0;
    if (p && !plain && *p == '^') {
        ++p;
        head->count = 1;
    }
    HksPatternNode *node = head + 1;
    HksPatternNode **link = &head->next;
    HksPatternNode **otherLink = 0;
    HksPatternNode *last = head;
    int single = 0;
    int captures = 0;
    int depth = 0;
    while (p != end) {
        HksPatternNode *next;
        const unsigned char c = plain ? 'x' : *p;
        switch (c) {
        case '$':
            if (p + 1 == end) {
                head->count |= 2;
                goto done;
            }
            goto literal;
        case '%': {
            const char *q = p + 1;
            if (q == end)
                return 0;
            const char e = *q;
            int n = 1;
            if ((unsigned)(e - '0') <= 9) {
                const int number = e - '0';
                int opened = 0;
                int closed = 0;
                for (HksPatternNode *it = head; it; it = it->next) {
                    if (it->type == HKS_PATTERN_CAPTURE_CLOSE) {
                        if (it->count == number) {
                            closed = 1;
                            break;
                        }
                    } else if (it->type == HKS_PATTERN_CAPTURE_OPEN) {
                        if (it->count == number)
                            opened = 1;
                    }
                }
                if (!(closed & opened))
                    return 0;
                node->type = HKS_PATTERN_BACKREFERENCE;
                node->count = number;
                node->set = 0;
                node->next = 0;
                node->alt = 0;
                next = node + 1;
            } else {
                const int i = classIndex(e);
                if (e == 'b') {
                    if (q + 1 == end)
                        return 0;
                    node->type = HKS_PATTERN_BALANCE;
                    node->count = 0;
                    node->set = 0;
                    node->next = 0;
                    node->alt = 0;
                    int *balance = reinterpret_cast<int *>(node + 1);
                    next = reinterpret_cast<HksPatternNode *>(balance + 2);
                    node->balance = balance;
                    balance[0] = q[1];
                    balance[1] = q[2];
                    n = 3;
                } else if (i < 20) {
                    node->type = HKS_PATTERN_CLASS;
                    node->count = 0;
                    node->set = 0;
                    node->next = 0;
                    node->alt = 0;
                    node->set = D_16bcf00[D_151f1b0[i] - 0x101];
                    next = node + 1;
                } else {
                    p = q;
                    goto literal;
                }
            }
            if (link)
                *link = node;
            link = &node->next;
            if (otherLink)
                *otherLink = node;
            p = q + n;
            single = 1;
            otherLink = 0;
            break;
        }
        case '(':
            node->type = HKS_PATTERN_CAPTURE_OPEN;
            node->count = ++captures;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            if (link)
                *link = node;
            if (otherLink)
                *otherLink = node;
            link = &node->next;
            if (p[1] == ')') {
                p += 2;
            } else {
                open[depth++] = node;
                ++p;
            }
            next = node + 1;
            single = 0;
            otherLink = 0;
            break;
        case ')': {
            if (depth == 0)
                return 0;
            --depth;
            const int number = open[depth]->count;
            node->type = HKS_PATTERN_CAPTURE_CLOSE;
            node->count = number;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            if (link)
                *link = node;
            link = &node->next;
            if (otherLink)
                *otherLink = node;
            ++p;
            next = node + 1;
            single = 0;
            otherLink = 0;
            break;
        }
        case '*':
        case '-': {
            if (!single)
                goto literal;
            HksPatternNode *before = head;
            while (before->next != last)
                before = before->next;
            const int type = c == '*' ? HKS_PATTERN_STAR : HKS_PATTERN_LAZY;
            HksPatternNode *other = 0;
            for (HksPatternNode *it = head; it; it = it->next) {
                if (it->alt == last) {
                    other = it;
                    break;
                }
            }
            node->type = type;
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            before->next = node;
            if (other)
                other->alt = node;
            node->alt = last;
            last->next = node;
            ++p;
            link = &node->next;
            next = node + 1;
            single = 0;
            otherLink = 0;
            break;
        }
        case '+':
            if (!single)
                goto literal;
            node->type = HKS_PATTERN_PLUS;
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = last;
            if (link)
                *link = node;
            link = &node->next;
            if (otherLink)
                *otherLink = node;
            ++p;
            next = node + 1;
            single = 0;
            otherLink = 0;
            break;
        case '.':
            node->type = HKS_PATTERN_ANY;
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            if (link)
                *link = node;
            link = &node->next;
            if (otherLink)
                *otherLink = node;
            ++p;
            next = node + 1;
            single = 1;
            otherLink = 0;
            break;
        case '?': {
            if (!single)
                goto literal;
            HksPatternNode *before = head;
            while (before->next != last)
                before = before->next;
            HksPatternNode *other = 0;
            for (HksPatternNode *it = head; it; it = it->next) {
                if (it->alt == last) {
                    other = it;
                    break;
                }
            }
            node->type = HKS_PATTERN_OPTIONAL;
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            before->next = node;
            if (other)
                other->alt = node;
            node->next = last;
            link = &last->next;
            ++p;
            next = node + 1;
            single = 0;
            otherLink = &node->alt;
            break;
        }
        case '[': {
            node->type = HKS_PATTERN_CLASS;
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            if (link)
                *link = node;
            u32 *set = reinterpret_cast<u32 *>(node + 1);
            if (otherLink)
                *otherLink = node;
            node->set = set;
            for (int i = 0; i < 8; ++i)
                set[i] = 0;
            ++p;
            if (*p == '^') {
                node->count = 1;
                ++p;
            }
            link = &node->next;
            next = reinterpret_cast<HksPatternNode *>(set + 8);
            int range = 0;
            int first = -1;
            const char *q;
            int n;
            do {
                const int s = *p;
                q = p;
                n = 1;
                if (s == '-' && first != -1) {
                    ++p;
                    range = 1;
                } else if (s == '%') {
                    if (p + 1 == end)
                        return 0;
                    const char e = p[1];
                    const int i = classIndex(e);
                    n = 2;
                    if (i < 20) {
                        if (range == 1)
                            return 0;
                        const u32 *bits = D_16bcf00[D_151f1b0[i] - 0x101];
                        for (int w = 0; w < 8; ++w)
                            set[w] |= bits[w];
                        p += 2;
                    } else {
                        p += 2;
                        if (range == 1) {
                            range = 0;
                            addRange(set, first, e);
                            first = -1;
                        } else if (*p == '-') {
                            first = e;
                        } else {
                            addChar(set, e);
                        }
                    }
                } else {
                    if (range == 1) {
                        range = 0;
                        addRange(set, first, s);
                        first = -1;
                    } else if (p[1] == '-') {
                        first = s;
                    } else {
                        addChar(set, s);
                    }
                    ++p;
                }
            } while (p != end && *p != ']');
            if (range == 1) {
                addChar(set, first);
                addChar(set, '-');
            }
            if (p == end)
                return 0;
            if (node->count) {
                for (int w = 0; w < 8; ++w)
                    set[w] = ~set[w];
            }
            p = q + n + 1;
            single = 1;
            otherLink = 0;
            break;
        }
        default:
        literal:
            node->type = static_cast<unsigned char>(*p);
            node->count = 0;
            node->set = 0;
            node->next = 0;
            node->alt = 0;
            if (link)
                *link = node;
            link = &node->next;
            if (otherLink)
                *otherLink = node;
            ++p;
            next = node + 1;
            single = 1;
            otherLink = 0;
            break;
        }
        last = node;
        node = next;
    }
done:
    if (depth != 0)
        return 0;
    node->type = HKS_PATTERN_END;
    node->count = 0;
    node->set = 0;
    node->next = 0;
    node->alt = 0;
    if (link)
        *link = node;
    if (otherLink)
        *otherLink = node;
    head->captureCount = captures;
    return head;
}
