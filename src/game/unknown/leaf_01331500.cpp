/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: one vertex input of the shader the function below writes
 * for: the stream it comes from, the register it lands in and its component
 * count (read at 0x1331640, 0x1331704, 0x133170a) */
struct Input01331500 { /* derived name */
    u8 stream;         /* +0x0 */
    u8 target;         /* +0x1 */
    u8 components;     /* +0x2 */
    u8 unknown3;
};

/* derived names: one resource slot of the shader: its kind and its register */
struct Slot01331500 { /* derived name */
    u8 kind;          /* +0x0 */
    u8 unknown1;
    u8 start; /* +0x2 */
    u8 unknown3;
};

/* derived names: what the function below reads of the description it is
 * given; the rest is not traced */
struct State01331500 { /* derived name */
    u16 unknown0;
    u16 flags;        /* +0x2: bit 0 chooses a register, bit 1 the two leading words */
    u8 firstRegister; /* +0x4 */
    u8 batch;         /* +0x5: the descriptors loaded at a time */
    u16 stepCount;    /* +0x6 */
    u8 unknown8[8];
    const u32 *steps; /* +0x10: per input, which index register it uses */
    u8 inputCount;    /* +0x18 */
    u8 unknown19;     /* +0x19 */
    u8 unknown1a;     /* +0x1a */
    u8 unknown1b;
    u32 slotCount;               /* +0x1c */
    const Input01331500 *inputs; /* +0x20 */
    const Slot01331500 *slots;   /* +0x28 */
    u32 remapCount;              /* +0x30 */
    const u32 *remap;            /* +0x38 */
};

/* FUN_01331500: the words of a vertex fetch program for the description:
 * two leading words when bit 1 is set and there are inputs, a word for each
 * of the two bytes at +0x19 / +0x1a that is set, then, a batch at a time: a
 * descriptor load per input (its stream looked up in the remap table when
 * there is one), a wait, and two words per input (the fetch and the move to
 * its register); a wait, the return, and the count of streams last. */
// NONMATCHING: 12/236, 844 bytes against 755 (three compiles). In the base's order: (1) the batch loop: the base
// tests `next < count` at the top of every pass and `j < batch` at the latch (0x1331633, 0x1331696); here the two
// tests are folded into one condition (both at the guard and at the latch), so the base's `break` did not share
// the loop's exit; (2) the second loop: the base tests `steps` inside the loop on every pass (0x13316f2); here the
// loop is copied on it (LoopUnswitch: the unit's budget, cookbook 830: a question for the unit this function
// belongs to, with the functions before it).
void FUN_01331500(u32 *out, const State01331500 *state) /* derived name */
{
    const u32 registers[4] = {0, 3, (state->flags & 1u) + 1, 2};
    const u32 leading = state->flags & 2;
    u32 table = 0xffffffff;
    for (u32 i = 0; i < state->slotCount; ++i) {
        if (state->slots[i].kind == 0x17)
            table = state->slots[i].start;
    }
    u32 n = 0;
    if (leading && state->inputCount) {
        out[0] = 0x360000ff;
        out[1] = 0x00ffffff;
        n = 2;
    }
    if (state->unknown19)
        out[n++] = 0x4a000000 | state->unknown19;
    if (state->unknown1a)
        out[n++] = 0x4a060600 | state->unknown1a;
    const u32 count = state->inputCount;
    const u32 batch = state->batch;
    u32 next = 0;
    u32 first = 0;
    while (first < count) {
        for (u32 j = 0; j < batch; ++j) {
            if (next >= count)
                break;
            u32 stream = state->inputs[next].stream;
            if (state->remap) {
                for (u32 k = 0; k < state->remapCount; ++k) {
                    if (state->remap[k] == stream) {
                        stream = k;
                        break;
                    }
                }
            }
            out[n++] = 0xc0800100 | ((stream & 0x3f) << 2) | ((table & 0x7e) << 8) |
                       (((state->firstRegister + j * 4) & 0x7f) << 15);
            ++next;
        }
        out[n++] = 0xbf8c007f;
        u32 target = state->firstRegister / 4;
        const u32 *steps = state->steps;
        const Input01331500 *inputs = state->inputs;
        for (; first < next; ++first, ++target) {
            u32 step = 0;
            if (steps && first < state->stepCount)
                step = steps[first];
            out[n++] = 0xe0002000 | (((inputs[first].components - 1) & 0x7f) << 18);
            out[n++] = 0x80000000 | (inputs[first].target << 8) | (registers[step] & 0xff) |
                       ((target & 0x1f) << 16);
        }
    }
    out[n++] = 0xbf8c0000;
    out[n++] = 0xbe802000;
    out[n] = state->remapCount ? state->remapCount : count;
}
