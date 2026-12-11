/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"

/* derived names: the node "FlowCondition2" (its message's name) that
 * FUN_005938b0's argument holds at +0x38: its conditions run in a mode give
 * an answer; the children at +0x48 are handed on when the argument's name
 * says so. */
struct FlowCondition2 /* derived name */
{
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags;         /* +0x28: bit 0 writes the message */
    int mode;                    /* +0x2c */
    Object016b9108 **conditions; /* +0x30 */
    unsigned conditionCount;     /* +0x38 */
    u8 unknown3c[0xc];
    Node583950 **children; /* +0x48 */
    unsigned count;        /* +0x50 */
};

/* derived name: a handler of an 'XFIT' owner: the node's conditions run
 * under an 'XAIT' owner built back from this one; when the argument's name
 * holds "inTrue" and the answer is set, or "inFalse" and it is not, the
 * owner's value and its type are given back before each child of the node
 * is handed on by the kind of the node it holds at +0x38. With bit 0 of
 * +0x28 the message follows. Returns 0. Handler unknown. */
// NONMATCHING: 55/127 single-unit, 653 bytes for 633 (round 1706E, 4 compiles + 2 unit-IR dumps): the
// owner's stores, the 32-byte vector constant, the run, the name test, the value saved through the stack
// with aligned moves and the children's loop are the base's. Left, in the function's order: (1) the base
// stores the owner's +0xc (0), +0x28 (the builder's) and +0x10 (0) AFTER the store of +0x120 and before
// the store of +0x100 (0x5939b9 to 0x5939ca), in that order; here they stand in the base constructor's
// order after +0x8. The twin FUN_00593e30 has the same three stores in the same place (0x593f9d on): a
// property of how the 'XAIT' owner is built from the 'XFIT' one, not found (the eight vector floats must
// be the 17th to 24th stores of the owner at the unit stage for the 32-byte store, so the three cannot
// simply be written in the body: the unit's dead-store pass would take the constructor's three away
// before the vectoriser counts). (2) The frame is 0x208 for 0x1f8: the saved value has its own slot
// (-0x220) where the base puts it in the owner's (-0x210): the owner's lifetime ends before the save in
// the base (the owner a local of a function in line that returns the answer; not written: one compile
// left untaken). (3) The base loads the value's type (0x593a4a) before the children's count is tested;
// here it is loaded after the test. (4) `xor edi, edi` for FUN_00c831d0's unread first argument is the
// single-unit build's; the link drops it.
int FUN_005938b0(ValueOwner583950 *self, NamedNode583950 *arg) /* derived name */
{
    FlowCondition2 *node = static_cast<FlowCondition2 *>(arg->target);
    XaitOwner583950 owner(*self);
    const int answer = owner.runChildren(node->mode, node->conditions, node->conditionCount);
    if (strstr(D_17ac870[arg->name].string0, answer ? "inTrue" : "inFalse")) {
        const Value583950 value = self->value;
        const int type = self->valueType;
        Node583950 **end = node->children + node->count;
        for (Node583950 **it = node->children; it != end; ++it) {
            Node583950 *child = *it;
            self->valueType = type;
            self->value = value;
            self->dispatchHeld(child);
        }
    }
    if (node->debugFlags & 1)
        FUN_00c831d0(0, "FlowCondition2(%s) : (eval) : %d\n", D_17ac870[node->name.index].string0,
                     answer);
    return 0;
}
