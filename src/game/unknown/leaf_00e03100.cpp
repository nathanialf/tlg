/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_node.h"
#include "tlg_game_node585ec0.h"

/* derived names: the value a node of FUN_00585ec0's kind keeps in the
 * owner's list: a time and the indices of the two children it falls
 * between (FUN_00bde500 is given it; FUN_00e03100 reads the indices at +0x4
 * and +0x8) */
struct Position00e03100 {
    float time;
    int first;  /* +0x4 */
    int second; /* +0x8 */
};

/* The owner is QlOwner00e03100 (tlg_device_thunk.h), built by FUN_00c65ff0. */

/* derived name: a ratio kept in [0, 1] (cookbook 11800: its own helper) */
static inline float clampUnit(float value)
{
    return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
}

/* derived name: where a time lies between two others, 0 at the first and 1
 * at the second; by reference: the three are read after both arrays'
 * blocks, the time first (0xe0343a to 0xe03443, 0xe0346f) */
static inline float fraction(const float &time, const float &from, const float &to)
{
    return (time - from) / (to - from);
}

/* derived names: a handler of the 'XAQL' owner (kind 39): when the node is in
 * the owner's list, FUN_00bde500 picks the two children its position falls
 * between, each is dispatched (the table read first), and the two values
 * they leave on the stack are popped (the second's first) and anything else
 * they left above the stack's height before them; the value pushed is the
 * first's eased to the second's by where the time falls in the first child's
 * span (to the second's start when its end is negative). Returns 0. */
// NONMATCHING: 986 bytes for 981, 255 of 272 by an aligned diff (round 2164B, 3 compiles): the
// children's reads are the base's (Node585ec0::child). Left: the first child's register (a copy
// `mov rsi, r13` before its slot 22), and the order in which the two arms number the time, the
// start and the length (`vmovss xmm4, [rsi]` first at 0xe0343a, its difference first)
int FUN_00e03100(QlOwner00e03100 *self, Node585ec0 *node)
{
    Handler583950 *handlers = self->handlers;
    if (!self->cursor.select(node))
        return 0;
    const Position00e03100 *position =
        reinterpret_cast<const Position00e03100 *>(self->cursor.value());
    const int height = self->top;
    int first = -1;
    int second = -1;
    FUN_00bde500(node, position, &first, &second);
    Node583950 *a = reinterpret_cast<Node583950 *>(node->child(first));
    Node583950 *b = reinterpret_cast<Node583950 *>(node->child(second));
    if (a && a->kind) {
        if (Handler583950 handler = handlers[a->kind])
            handler(self, a);
    }
    if (b && b->kind) {
        if (Handler583950 handler = handlers[b->kind])
            handler(self, b);
    }
    float to = 0.0f;
    float from = 0.0f;
    if (self->top > height)
        to = self->pop();
    if (self->top > height)
        from = self->pop();
    while (self->top > height)
        self->pop();
    if (self->top < 15) {
        float weight = 0.0f;
        if (position->second >= 0) {
            const int i = position->first;
            if (i < position->second) {
                const float start = node->starts[i];
                const float *end = &node->ends[i];
                if (*end < 0.0f)
                    end = &node->starts[position->second];
                weight = clampUnit(fraction(position->time, start, *end));
            } else if (i > position->second) {
                weight = clampUnit(fraction(position->time, node->starts[i], node->ends[i]));
            }
        }
        self->values[++self->top] = from + (to - from) * weight;
    }
    return 0;
}
