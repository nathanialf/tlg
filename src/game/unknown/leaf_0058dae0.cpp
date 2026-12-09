/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_clamp.h"

/* derived names: the node FUN_0058dae0 is given: bit 0 of +0x28 leaves the
 * time step alone, the child at +0x30, the factor a first run starts from
 * at +0x38 and its bounds at +0x3c and +0x40 (a negative upper bound is
 * none) */
struct ScaleNode58dae0 /* derived name */
{
    u8 unknown0[0x28];
    unsigned flags; /* +0x28 */
    u8 unknown2c[4];
    Node583950 *child; /* +0x30 */
    float initial;     /* +0x38 */
    float minimum;     /* +0x3c */
    float maximum;     /* +0x40 */
};

/* derived names: a handler's body (FUN_0058da00 and FUN_0058da10 call it):
 * the node's child run with the owner's time step scaled. The node's value
 * is the factor (-1 on the first run: the node's initial one is taken),
 * held between the node's bounds; the child is handed to the handler of its
 * kind with the step multiplied by it and the time left at +0xf4 set to -1;
 * the time the child leaves there is divided by the factor (a factor of 0
 * leaves it), the step put back. The owner's +0xd8 becomes the node's state
 * (0 becomes 1 on the first run; a state other than 0 and 1 runs nothing). */
// NONMATCHING: FUN_0058dae0 (round 1699E, 5 compiles + 1 diagnostic): 579 bytes for 580, 145/160.
// Left, one thing: the flag's test. The base holds the factor between its bounds whatever the flag
// says and chooses after it (`mov ecx, [rsi + 0x28]; test cl, 1; mov ecx, 0x3f800000; cmove ecx,
// [rax]; mov [rbp - 0x34], ecx`, 0x58dc5f); the build tests the flag first and jumps round the
// bounds. Round 1700E (4 compiles + 2 unit IR dumps): three forms excluded by bytes. (1) `factor =
// clampTo(factor, low, high); if (node->flags & 1) factor = 1.0f;`: 497 bytes, no frame slots;
// (2) `const float &held = clampTo(...); factor = node->flags & 1 ? 1.0f : held;`: the same 497;
// (3) `const float &held = clampTo(...); if (flags & 1) factor = 1.0f; else factor = held;`: this
// form's code exactly (the choice of the address sinks into the arm). Mechanism, read from the IR
// after each pass: the slots live while the load through clampTo's address has ONE use, the store
// to the factor: InstCombine then loads it as an i32 through a bitcast of the address, and SROA
// does not open a phi of addresses whose user is a bitcast. In (1) the first SimplifyCFG makes
// `select flag, 1.0, loaded` before that InstCombine: the load has two uses, stays a float, SROA
// opens the phi and the slots go. The base's block is `load i32 (the address); select flag,
// 0x3f800000, loaded; store`: the load unconditional AND typed i32, so the flag's store was
// joined with it only after the first InstCombine. A source that delays that join (the clamp
// assigned inside a function inlined later, or a store between the two statements) is not found.
// Found on the way: the three floats stay
// in the frame under the guard because clampTo's choice of an address among the three is nested
// (neither the scalar replacement nor InstCombine opens a choice whose arm is a choice); the
// bounds are values, not std::max by reference (`vmaxss`, the blend); the factor is declared after
// the bounds (its slot the lowest); `case 1` stands before `case 0` (the base tests 0 first: the
// case that follows the switch is tested last).
void FUN_0058dae0(FrameOwner583950 *self, ScaleNode58dae0 *node) /* derived name */
{
    float *value = self->cursor.select(node) ? reinterpret_cast<float *>(self->cursor.value()) : 0;
    u8 *state = self->selectState(node);
    float last;
    switch (*state) {
    case 1:
        last = *value;
        break;
    case 0:
        *state = 1;
        *value = -1.0f;
        last = -1.0f;
        break;
    default:
        self->unknownd8 = *state;
        return;
    }
    const float low = node->minimum < 0.0f ? 0.0f : node->minimum;
    const float high = node->maximum < 0.0f  ? 3.40282347e+38f
                       : low < node->maximum ? node->maximum
                                             : low;
    float factor = last < 0.0f ? node->initial : last;
    if (node->flags & 1)
        factor = 1.0f;
    else
        factor = clampTo(factor, low, high);
    const float step = self->timeStep;
    self->timeStep = factor * step;
    self->unknownf4 = -1.0f;
    float left = -1.0f;
    Node583950 *child = node->child;
    if (child && child->kind) {
        Handler583950 handler = self->handlers[child->kind];
        if (handler) {
            handler(self, child);
            left = self->unknownf4;
        }
    }
    if (factor != 0.0f)
        left = left / factor;
    self->timeStep = step;
    self->unknownf4 = left;
    self->unknownd8 = *state;
}
