/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* the unpacks (generated from the base by tools/gen_data_inc.py,
 * docs/DECISIONS.md D18) */
const Unpack01327490 D_16c5520[14] = {
#include "gen/D_16c5520.inc"
};

/* derived names: the inverse of FUN_01326d20: each component's bits taken
 * from the words at its first bit and masked to its width, the four
 * unpacked with the conversion the swizzle's bits 8 to 11 select, and four
 * floats chosen by the swizzle (three bits each from bit 12: 0 to 3 the
 * constants 0, 1, 0, 0, 4 to 7 the unpacked values) */
// NONMATCHING: the frame and the unpacking loop are the base's; the lanes' selection after the call is scheduled otherwise (the base computes the second and fourth indices before the constants' store and stores two outputs before the fourth load)
void FUN_013282e0(const Format01327490 *__restrict format, float *out, const u32 *in, u32 swizzle)
{
    float lanes[8];
    u32 packed[4];
    for (int i = 0; i < 4; ++i) {
        const u8 word = format->offsets[i] / 32;
        packed[i] = (in[word] >> (format->offsets[i] % 32)) & u32((1ull << format->bits[i]) - 1);
    }
    float values[4];
    D_16c5520[(swizzle >> 8) & 15](values, packed, format);
    lanes[0] = 0.0f;
    lanes[1] = 1.0f;
    lanes[2] = 0.0f;
    lanes[3] = 0.0f;
    lanes[4] = values[0];
    lanes[5] = values[1];
    lanes[6] = values[2];
    lanes[7] = values[3];
    const float x = lanes[(swizzle >> 12) & 7];
    const float y = lanes[(swizzle >> 15) & 7];
    const float z = lanes[(swizzle >> 18) & 7];
    const float w = lanes[(swizzle >> 21) & 7];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
