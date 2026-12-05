/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* the packs (generated from the base by tools/gen_data_inc.py,
 * docs/DECISIONS.md D18) */
const Pack01327490 D_16c54b0[14] = {
#include "gen/D_16c54b0.inc"
};

/* derived names: packs four floats chosen by the swizzle (three bits each
 * from bit 12: 0 to 3 the constants 0, 1, 0, 0, 4 to 7 the inputs) with the
 * conversion its bits 8 to 11 select, each packed value or'd into the words
 * at its component's first bit, a value of 8 or 16 bits repeated over the
 * first word */
// NONMATCHING: the frame, the selection and the packing are the base's; the four lanes' loads take edx, esi, edi where the base has the packed buffer's `lea rdi` first and takes r8d, edx, esi (the scheduler places the lea after the four stores here)
void FUN_01326d20(const Format01327490 *__restrict format, u32 *__restrict out, const float *in,
                  u32 swizzle)
{
    const float lanes[8] = {0.0f, 1.0f, 0.0f, 0.0f, in[0], in[1], in[2], in[3]};
    const float x = lanes[(swizzle >> 12) & 7];
    const float y = lanes[(swizzle >> 15) & 7];
    const float z = lanes[(swizzle >> 18) & 7];
    const float w = lanes[(swizzle >> 21) & 7];
    const float values[4] = {x, y, z, w};
    u32 packed[4];
    D_16c54b0[(swizzle >> 8) & 15](packed, values, format);
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    for (int i = 0; i < 4; ++i) {
        const u32 value = packed[i] << (format->offsets[i] % 32);
        const u8 word = format->offsets[i] / 32;
        out[word] |= value;
    }
    switch (format->elementBits) {
    case 8:
        out[0] |= out[0] << 8;
    case 16:
        out[0] |= out[0] << 16;
    }
}
