/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_gnm.h"

#define GNMX_HELPERS_HEADER /* derived name */                                                     \
    "D:\\trico\\engine\\anzu\\engine_src\\props\\..\\..\\external\\ps4\\include_common\\gnmx/helpers.h"

/* derived names: the device context as far as read here: a flag at
 * +0x44c8, the changes' bits at +0x46a0, the command buffer at +0x47c0, a
 * 64-bit word at +0x130e0 and a flag at +0x130e8 */
struct Context00bb2640 { /* derived name */
    u8 unknown0[0x44c8];
    bool unknown44c8; /* +0x44c8 */
    u8 unknown44c9[0x46a0 - 0x44c9];
    u8 changed46a0; /* +0x46a0: bit 1 set by FUN_00bb2780 */
    u8 unknown46a1[0x47c0 - 0x46a1];
    CommandBuffer01496a80 commands; /* +0x47c0 */
    u8 unknown47e8[0x130e0 - 0x47e8];
    u64 unknown130e0;  /* +0x130e0 */
    bool unknown130e8; /* +0x130e8 */
};

/* derived name: a target whose 64-bit word at +0x60 the context takes */
struct Target00bb2640 { /* derived name */
    u8 unknown0[0x60];
    u64 unknown60; /* +0x60 */
};

struct Object00bb2640 { /* derived name */
    u8 unknown0[0x2d8];
    Context00bb2640 *context; /* +0x2d8 */
    u8 unknown2e0[0x8900 - 0x2e0];
    Target00bb2640 *targets[2]; /* +0x8900 */
};

extern int D_58b6178; /* derived name: the target chosen, 0 or 1 */

/* derived name: a value held between two others */
template <class T> static inline T clamp(T value, T low, T high)
{
    return value < low ? low : (value > high ? high : value);
}

/* convertF32ToS2_6 (the name its report gives, 0x15ae8f7): a float as a
 * signed fixed-point number with six bits of fraction, held to its eight
 * bits */
static inline u32 convertF32ToS2_6(float f)
{
    GNM_ASSERT_MSG(GNMX_HELPERS_HEADER, 52, f > -2.0f && f <= 2.0f,
                   "f (%f) must be in the range (-2..2)", f);
    const int fixed = static_cast<int>(f * 64.0f);
    return static_cast<u32>(clamp(fixed, -128, 127)) & 0xff;
}

/* derived name: the context's value set from the float given (0.5 or -0.5
 * by FUN_00bb2640): the wait FUN_00bb2780 writes, then the register 0x382
 * with the value in bits 16 to 23 */
void FUN_00bb47a0(Context00bb2640 *context, float value) /* derived name */
{
    const u32 fixed = convertF32ToS2_6(value);
    CommandBuffer01496a80 &commands = context->commands;
    const u64 address = reinterpret_cast<u64>(commands.allocateFromCommandBuffer(sizeof(u32), 3));
    commands.dmaData(address, 0, sizeof(u32), 0xc4004000);

    if (commands.remaining() >= 5 || commands.reserve(&commands, 5, commands.userData)) {
        const u32 low = u32(address) & 0xfffffffc;
        const u32 high = u32(u8(address >> 32)) | 0x40000000;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0034800;
        packet[1] = 0x630;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        packet = commands.cursor;
        packet[0] = 0xc0034800;
        packet[1] = 0x630;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        commands.cursor += 5;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u64 mask = memory ? 0xfffffffc : 0xffff;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = u32(address & mask);
        packet[3] = u16(address >> 32);
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 3 || commands.reserve(&commands, 3, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0017900;
        packet[1] = 0x382;
        packet[2] = 0x41000020 | fixed << 16;
        commands.cursor = packet + 3;
    }
}

/* derived name: with a first target, the chosen target's word given to the
 * context, the context registers 0x20d (2) and 0x2a6 (1) written and the
 * context's value set to 0.5 for target 1, -0.5 for target 0 */
// NONMATCHING: 312 bytes against the base's 308 (round 1027E, 1 compile): every instruction equal but the end: the base
// keeps `call FUN_00bb47a0` with the early return's epilogue shared after it, this build a sibling call (the call
// marked tail at the unit stage, CodeGenPrepare's return duplication). Lead: a local's address leaving the function at
// the unit stage (cookbook 6641), e.g. FUN_00bb47a0 taking the value as `const float &` and the link's argument
// promotion making it a register (its only other caller is FUN_00b9ced0, six calls). Round 1032E, read, nothing
// compiled: argument promotion runs in the unit pipeline only at -O3 (PassManagerBuilder.cpp:225) and needs local
// linkage (ArgumentPromotion.cpp:209), and the module never makes an external definition local
// (tools/game_module.py step 3a): the callee must be static beside FUN_00b9ced0 (0x12cbf bytes) or an inline
// definition, and with this as its only caller the link inlines it. Needs FUN_00b9ced0 written first.
void FUN_00bb2640(Object00bb2640 *self) /* derived name */
{
    if (!self->targets[0])
        return;
    Context00bb2640 *context = self->context;
    context->unknown130e0 = self->targets[D_58b6178]->unknown60;
    context->unknown44c8 = true;
    self->context->commands.setContextRegister(0x20d, 2);
    self->context->commands.setContextRegister(0x2a6, 1);
    FUN_00bb47a0(self->context, D_58b6178 ? 0.5f : -0.5f);
}

/* derived name: with a first target, the context's word and flag reset, the
 * context registers 0x20d and 0x2a6 cleared, then the GPU made to wait for
 * its own writes: a label in the buffer (four bytes aligned to eight)
 * cleared by a DMA packet, written at the end of the pipe (the packet
 * 0xc0034800 for the register 0x630, written twice as the base does) and
 * waited for (0xc0053c00); the register 0x382 set, the context register 6
 * cleared, and the context's targets marked changed */
void FUN_00bb2780(Object00bb2640 *self) /* derived name */
{
    if (!self->targets[0])
        return;
    Context00bb2640 *context = self->context;
    context->unknown130e0 = 0;
    context->unknown44c8 = true;
    self->context->commands.setContextRegister(0x20d, 0);
    self->context->commands.setContextRegister(0x2a6, 0);
    CommandBuffer01496a80 &commands = self->context->commands;
    u32 *label = nullptr;
    if (commands.remaining() >= 6 || commands.reserve(&commands, 6, commands.userData)) {
        u32 *packet = commands.cursor;
        u32 *aligned = reinterpret_cast<u32 *>((reinterpret_cast<u64>(packet + 2) + 7) & ~7ul);
        const u32 padding = static_cast<u32>(aligned - (packet + 2));
        const u32 dwords = padding + 3;
        packet[0] = 0xc0001000 | (dwords - 2) << 16;
        packet[1] = 0x68753000;
        label = packet + 2 + padding;
        commands.cursor = packet + dwords;
    }
    const u64 address = reinterpret_cast<u64>(label);
    commands.dmaData(address, 0, sizeof(u32), 0xc4004000);

    if (commands.remaining() >= 5 || commands.reserve(&commands, 5, commands.userData)) {
        const u32 low = u32(address) & 0xfffffffc;
        const u32 high = u32(u8(address >> 32)) | 0x40000000;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0034800;
        packet[1] = 0x630;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        packet = commands.cursor;
        packet[0] = 0xc0034800;
        packet[1] = 0x630;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        commands.cursor += 5;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u64 mask = memory ? 0xfffffffc : 0xffff;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = u32(address & mask);
        packet[3] = u16(address >> 32);
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 3 || commands.reserve(&commands, 3, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0017900;
        packet[1] = 0x382;
        packet[2] = 0x41000040;
        commands.cursor = packet + 3;
    }
    self->context->commands.setContextRegister(6, 0);
    context = self->context;
    context->unknown130e8 = false;
    context->changed46a0 |= 2;
}
