/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: FUN_01326d20 with two kinds of format reordered after the
 * packing: 0x20 copies the second byte over the fourth, 0x21 moves the
 * first word up a byte with its second byte below */
// NONMATCHING: FUN_01326d20's residual only (the lanes' registers and the `lea rdi` placed after the four stores)
void FUN_01328ff0(const Format01327490 *__restrict format, u32 *__restrict out, const float *in,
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
    if (format->kind == 0x21) {
        out[0] = (out[0] << 8) | ((out[0] >> 8) & 0xff);
    } else if (format->kind == 0x20) {
        u8 *bytes = reinterpret_cast<u8 *>(out);
        bytes[3] = bytes[1];
    }
    switch (format->elementBits) {
    case 8:
        out[0] |= out[0] << 8;
    case 16:
        out[0] |= out[0] << 16;
    }
}
