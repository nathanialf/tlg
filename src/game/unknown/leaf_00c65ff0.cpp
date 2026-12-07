/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_log.h"

extern const char D_15b2ced[]; /* "FlowNormalize(%s) : (in_value => out_value) : %f => %f\n" */

struct Object00e034e0;
struct Argument00e034e0;
struct Node585ec0;
int FUN_00e03100(QlOwner00e03100 *self, Node585ec0 *node);          /* derived name */
int FUN_00e034e0(Object00e034e0 *self, Argument00e034e0 *argument); /* derived name */

/* derived names: the handler of node kind 19 in the 'XFIT' owners' default
 * table (FlowNormalize): the node's divisor is dispatched with an 'XAQL'
 * owner of its own table (kinds 39 and 40), and the value it leaves on that
 * owner's stack divides the owner's float; the fraction of the quotient
 * (0 when the divisor is not above 0) is the value each child of the node
 * dispatches the node it holds at +0x38 with (type 4), and a message is
 * written when the node asks for one. Returns 0. */
int FUN_00c65ff0(ValueOwner583950 *self, void *arg) /* derived name */
{
    ParentNode583950Kind19 *node =
        static_cast<ParentNode583950Kind19 *>(static_cast<NamedNode583950 *>(arg)->target);
    const float in = self->floatValue;
    HandlerTable583950 table;
    table.handlers[39] = reinterpret_cast<Handler583950>(FUN_00e03100);
    table.handlers[40] = reinterpret_cast<Handler583950>(FUN_00e034e0);
    QlOwner00e03100 owner(*self, table.handlers);
    owner.dispatch(node->divisor);
    const float divisor = owner.pop();
    float out = 0.0f;
    if (divisor > 0.0f) {
        const float quotient = in / divisor;
        out = quotient - (int)quotient;
    }
    Node583950 **end = node->children + node->count;
    for (Node583950 **child = node->children; child != end; ++child) {
        Node583950 *next = *child;
        self->valueType = 4;
        self->floatValue = out;
        self->dispatchHeld(next);
    }
    if (node->debugFlags & 1)
        FUN_00c831d0(self, D_15b2ced, D_17ac870[node->name.index].string0, in, out);
    return 0;
}
