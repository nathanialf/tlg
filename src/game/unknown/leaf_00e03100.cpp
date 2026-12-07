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

/* derived names: the owner FUN_00c65ff0 builds on its stack ('XAQL', 0x4c514158
 * at 0xc66074), whose table holds FUN_00e03100 at kind 39 and FUN_00e034e0 at
 * kind 40 (0xc66040): a stack of sixteen floats at +0xf0, the index of its top
 * at +0x130 (-1 when empty, 0xc660e2). A pop of an empty stack gives 0; a push
 * past the sixteenth is dropped. */
struct QlOwner00e03100 : Owner583950 {
    float pop()
    {
        float value = 0.0f;
        if (top >= 0) {
            value = values[top];
            --top;
        }
        return value;
    }

    void push(float value)
    {
        if (top < 15)
            values[++top] = value;
    }

    float values[16]; /* +0xf0 */
    int top;          /* +0x130 */
};

/* derived name: a ratio kept in [0, 1] (cookbook 11800: its own helper) */
static inline float clampUnit(float value)
{
    return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
}

/* derived names: a handler of the 'XAQL' owner (kind 39): when the node is in
 * the owner's list, FUN_00bde500 picks the two children its position falls
 * between, each is dispatched (the table read first), and the two values
 * they leave on the stack are popped (the second's first) and anything else
 * they left above the stack's height before them; the value pushed is the
 * first's eased to the second's by where the time falls in the first child's
 * span (to the second's start when its end is negative). Returns 0. */
// NONMATCHING: 970 bytes for 981, 219 of 272 by an aligned diff (round 1469E, 3 compiles): the two
// children's references are FUN_00585ec0's class (the base keeps the child in a register of its own,
// `mov r12, rcx` on every edge through the raise and the drop, and compares `cmp eax, [rbx+0x30]`; here
// the child shares the reference's register and the compare is `cmp [rbx+0x30], eax`); then the time
// read before the span's arrays in the second arm and a loop's alignment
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
    Node583950 *a = reinterpret_cast<Node583950 *>(node->child(first).get());
    Node583950 *b = reinterpret_cast<Node583950 *>(node->child(second).get());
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
                weight = clampUnit((position->time - start) / (*end - start));
            } else if (i > position->second) {
                weight = clampUnit((position->time - node->starts[i]) /
                                   (node->ends[i] - node->starts[i]));
            }
        }
        self->values[++self->top] = from + (to - from) * weight;
    }
    return 0;
}
