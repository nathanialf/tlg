/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* The graphics library's setArrayView of a depth target and of a texture
 * (the name and the header paths from their assertion messages), emitted out
 * of line here: each checks the two slice indices and their order, reporting
 * a failure through FUN_012fbca0 (file, line, function, format, values) and
 * a debug trap, then packs the base index and the last one into one
 * register word. The records' other words are not traced. */
void DepthRenderTarget01499280::setArrayView(u32 baseArraySliceIndex, u32 lastArraySliceIndex)
{
    if (!(baseArraySliceIndex < 2048)) {
        FUN_012fbca0(DEPTH_TARGET_HEADER, 386, "setArrayView",
                     "baseArraySliceIndex (%u) must be in the range [0..2047].",
                     baseArraySliceIndex);
        DEBUG_BREAK();
    }
    if (!(lastArraySliceIndex < 2048)) {
        FUN_012fbca0(DEPTH_TARGET_HEADER, 387, "setArrayView",
                     "lastArraySliceIndex (%u) must be in the range [0..2047].",
                     lastArraySliceIndex);
        DEBUG_BREAK();
    }
    if (!(baseArraySliceIndex <= lastArraySliceIndex)) {
        FUN_012fbca0(DEPTH_TARGET_HEADER, 388, "setArrayView",
                     "baseArraySliceIndex (%u) must not be larger than lastArraySliceIndex (%u)",
                     baseArraySliceIndex, lastArraySliceIndex);
        DEBUG_BREAK();
    }
    sliceView = (sliceView & 0xff001800) | (baseArraySliceIndex & 0x7ff) |
                ((lastArraySliceIndex << 13) & 0xffe000);
}

void Texture01499fa0::setArrayView(u32 baseArraySliceIndex, u32 lastArraySliceIndex)
{
    if (!(baseArraySliceIndex < 8192)) {
        FUN_012fbca0(TEXTURE_HEADER, 488, "setArrayView",
                     "baseArraySliceIndex (%u) must be in the range [0..8191].",
                     baseArraySliceIndex);
        DEBUG_BREAK();
    }
    if (!(lastArraySliceIndex < 8192)) {
        FUN_012fbca0(TEXTURE_HEADER, 489, "setArrayView",
                     "lastArraySliceIndex (%u) must be in the range [0..8191].",
                     lastArraySliceIndex);
        DEBUG_BREAK();
    }
    if (!(baseArraySliceIndex <= lastArraySliceIndex)) {
        FUN_012fbca0(TEXTURE_HEADER, 490, "setArrayView",
                     "baseArraySliceIndex (%u) must be <= lastArraySliceIndex (%u).",
                     baseArraySliceIndex, lastArraySliceIndex);
        DEBUG_BREAK();
    }
    sliceView = (sliceView & 0xfc000000) | (baseArraySliceIndex & 0x1fff) |
                ((lastArraySliceIndex << 13) & 0x3ffe000);
}

/* derived name: the first and the last mip level, none for a multisampled
 * type, whose fields are its fragments. No copy of its own in the base: the
 * view makers have it in line (0x1324ec5, 0x1322151, 0x1322227, 0x13223b5),
 * with its body's own order of the two levels and the word (0x1322189,
 * 0x132224c, 0x13223e9), which a caller's unit would have made another:
 * defined out of line here, beside setArrayView, and in line at the link */
void Texture01499fa0::setMipLevelRange(u32 baseLevel, u32 lastLevel)
{
    if (getType() < TEXTURE_TYPE_2D_MSAA)
        word0c = (word0c & ~0xff000u) | (baseLevel & 0xf) << 12 | (lastLevel & 0xf) << 16;
}
