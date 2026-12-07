/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node585ec0.h"

/* derived names: the child whose start the time has passed last (from the
 * end), and the first child whose span holds it (its end its own, or the
 * next child's start; the last child's end the node's when it is negative,
 * and the last child tried only when the node's span is not empty). Both
 * found: the same child gives it and the one after it (the first again
 * past the end), a later span gives that child alone. Only the start: the
 * child after it (past the end the first when the span is not empty, else
 * the child itself). Only the span: that child. */
// NONMATCHING: 81/93, the start-only tail: the base reads the node's span unconditionally
// (`xor ebx, ebx; ...; jb; mov ebx, esi`) and then `cmp eax, r8d; cmovl ebx, eax` for the
// next child; this form branches over the span's loads. The span-first select (`next = begin
// < end ? 0 : started; if (started + 1 < count) next = started + 1;`) gives the select but
// moves the first loop's `mov esi, -1` out of the loop (3 compiles, round 1229S)
void FUN_00bde500(Node585ec0 *node, const void *value, int *first, int *second)
{
    *first = -1;
    *second = -1;
    const float time = *static_cast<const float *>(value);
    const int count = node->count;
    int started = -1;
    for (int i = count - 1; i >= 0; --i) {
        if (time >= node->starts[i]) {
            started = i;
            break;
        }
    }
    int during = -1;
    for (int i = 0; i < count - 1; ++i) {
        float end = node->ends[i];
        if (end < 0)
            end = node->starts[i + 1];
        if (end >= 0 && time < end) {
            during = i;
            break;
        }
    }
    if (during < 0 && node->begin < node->end) {
        const int last = count - 1;
        const float &end = node->ends[last] < 0 ? node->end : node->ends[last];
        if (end >= 0 && time < end)
            during = last;
    }
    if (started >= 0 && during >= 0) {
        if (started < during) {
            *first = during;
            *second = -1;
        } else if (started == during) {
            *first = started;
            *second = started + 1 < count ? started + 1 : 0;
        }
    } else if (started >= 0) {
        int next = started + 1;
        if (next >= count)
            next = node->begin < node->end ? 0 : started;
        *first = next;
        *second = -1;
    } else if (during >= 0) {
        *first = during;
        *second = -1;
    }
}
