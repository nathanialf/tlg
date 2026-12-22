/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_object016d7fa8.h"

/* derived names: FUN_0131e4d0 is this file's static initializer: it fills the
 * table of format words at 0x5adab00, indexed by a Direct3D surface format
 * (the entries follow the order of the public DXGI_FORMAT numbers, 0 to 99),
 * each the kind, the channel type and the source of the four channels (0 and
 * 1 the constants, 4 to 7 the first to the fourth component) of the format
 * the graphics library has for it, or 0 for none. The words are stored at run
 * time (0x131e4f0 to 0x131e5c4): each entry is a named constant copied whole,
 * where a word written in place would be static data.
 * Read by FUN_00d6ef10, FUN_00d6fa40 and the render targets. */

/* derived names: the format words: the kind, the channel type and the four channels */
static const Format012fd300 FORMAT_NONE = {{{0, 0, 0, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R32G32B32A32_UINT = {{{14, 4, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R32G32B32A32_FLOAT = {{{14, 7, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R32G32B32A32_SINT = {{{14, 5, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R32G32B32_UINT = {{{13, 4, 4, 5, 6, 0, 0}}};
static const Format012fd300 FORMAT_R32G32B32_FLOAT = {{{13, 7, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_R16G16B16A16_UINT = {{{12, 4, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R16G16B16A16_FLOAT = {{{12, 7, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R16G16B16A16_UNORM = {{{12, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R16G16B16A16_SNORM = {{{12, 1, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R16G16B16A16_SINT = {{{12, 5, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R32G32_UINT = {{{11, 4, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R32G32_FLOAT = {{{11, 7, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R32G32_SINT = {{{11, 5, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R10G10B10A2_UINT = {{{9, 4, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R10G10B10A2_UNORM = {{{9, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R11G11B10_FLOAT = {{{6, 7, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_R8G8B8A8_UINT = {{{10, 4, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R8G8B8A8_UNORM = {{{10, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R8G8B8A8_SRGB = {{{10, 9, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R8G8B8A8_SNORM = {{{10, 1, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R8G8B8A8_SINT = {{{10, 5, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_R16G16_UINT = {{{5, 4, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R16G16_FLOAT = {{{5, 7, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16G16_UNORM = {{{5, 0, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16G16_SNORM = {{{5, 1, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16G16_SINT = {{{5, 5, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R32_UINT = {{{4, 4, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R32_FLOAT = {{{4, 7, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R32_SINT = {{{4, 5, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R8G8_UINT = {{{3, 4, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R8G8_UNORM = {{{3, 0, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R8G8_SNORM = {{{3, 1, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_R8G8_SINT = {{{3, 5, 4, 5, 0, 0, 0}}};
static const Format012fd300 FORMAT_R16_UINT = {{{2, 4, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R16_FLOAT = {{{2, 7, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16_UNORM = {{{2, 0, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16_SNORM = {{{2, 1, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R16_SINT = {{{2, 5, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R8_UINT = {{{1, 4, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_R8_UNORM = {{{1, 0, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R8_SNORM = {{{1, 1, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_R8_SINT = {{{1, 5, 4, 0, 0, 0, 0}}};
static const Format012fd300 FORMAT_A8_UNORM = {{{1, 0, 0, 0, 0, 4, 0}}};
static const Format012fd300 FORMAT_R9G9B9E5_FLOAT = {{{34, 7, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_R8G8_B8G8_UNORM = {{{33, 0, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_G8R8_G8B8_UNORM = {{{32, 0, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_BC1_UNORM = {{{35, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC1_SRGB = {{{35, 9, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC2_UNORM = {{{36, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC2_SRGB = {{{36, 9, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC3_UNORM = {{{37, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC3_SRGB = {{{37, 9, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC4_UNORM = {{{38, 0, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_BC4_SNORM = {{{38, 1, 4, 0, 0, 1, 0}}};
static const Format012fd300 FORMAT_BC5_UNORM = {{{39, 0, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_BC5_SNORM = {{{39, 1, 4, 5, 0, 1, 0}}};
static const Format012fd300 FORMAT_B5G6R5_UNORM = {{{16, 0, 6, 5, 4, 1, 0}}};
static const Format012fd300 FORMAT_B5G5R5A1_UNORM = {{{17, 0, 6, 5, 4, 7, 0}}};
static const Format012fd300 FORMAT_B8G8R8A8_UNORM = {{{10, 0, 6, 5, 4, 7, 0}}};
static const Format012fd300 FORMAT_B8G8R8X8_UNORM = {{{10, 0, 6, 5, 4, 1, 0}}};
static const Format012fd300 FORMAT_B8G8R8A8_SRGB = {{{10, 9, 6, 5, 4, 7, 0}}};
static const Format012fd300 FORMAT_B8G8R8X8_SRGB = {{{10, 9, 6, 5, 4, 1, 0}}};
static const Format012fd300 FORMAT_BC6H_UNORM = {{{40, 0, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_BC6H_SNORM = {{{40, 1, 4, 5, 6, 1, 0}}};
static const Format012fd300 FORMAT_BC7_UNORM = {{{41, 0, 4, 5, 6, 7, 0}}};
static const Format012fd300 FORMAT_BC7_SRGB = {{{41, 9, 4, 5, 6, 7, 0}}};

Format012fd300 D_5adab00[100] = {
    /* 0: unknown */
    FORMAT_NONE,
    /* 1: R32G32B32A32 */
    FORMAT_R32G32B32A32_UINT,
    FORMAT_R32G32B32A32_FLOAT,
    FORMAT_R32G32B32A32_UINT,
    FORMAT_R32G32B32A32_SINT,
    /* 5: R32G32B32 */
    FORMAT_R32G32B32_UINT,
    FORMAT_R32G32B32_FLOAT,
    FORMAT_R32G32B32_UINT,
    FORMAT_R32G32B32_UINT,
    /* 9: R16G16B16A16 */
    FORMAT_R16G16B16A16_UINT,
    FORMAT_R16G16B16A16_FLOAT,
    FORMAT_R16G16B16A16_UNORM,
    FORMAT_R16G16B16A16_UINT,
    FORMAT_R16G16B16A16_SNORM,
    FORMAT_R16G16B16A16_SINT,
    /* 15: R32G32 */
    FORMAT_R32G32_UINT,
    FORMAT_R32G32_FLOAT,
    FORMAT_R32G32_UINT,
    FORMAT_R32G32_SINT,
    /* 19: R32G8X24 and its views: none */
    FORMAT_NONE,
    FORMAT_NONE,
    FORMAT_NONE,
    FORMAT_NONE,
    /* 23: R10G10B10A2 */
    FORMAT_R10G10B10A2_UINT,
    FORMAT_R10G10B10A2_UNORM,
    FORMAT_R10G10B10A2_UINT,
    /* 26: R11G11B10 */
    FORMAT_R11G11B10_FLOAT,
    /* 27: R8G8B8A8 */
    FORMAT_R8G8B8A8_UINT,
    FORMAT_R8G8B8A8_UNORM,
    FORMAT_R8G8B8A8_SRGB,
    FORMAT_R8G8B8A8_UINT,
    FORMAT_R8G8B8A8_SNORM,
    FORMAT_R8G8B8A8_SINT,
    /* 33: R16G16 */
    FORMAT_R16G16_UINT,
    FORMAT_R16G16_FLOAT,
    FORMAT_R16G16_UNORM,
    FORMAT_R16G16_UINT,
    FORMAT_R16G16_SNORM,
    FORMAT_R16G16_SINT,
    /* 39: R32 */
    FORMAT_R32_UINT,
    FORMAT_R32_FLOAT,
    FORMAT_R32_FLOAT,
    FORMAT_R32_UINT,
    FORMAT_R32_SINT,
    /* 44: R24G8 and its views: none */
    FORMAT_NONE,
    FORMAT_NONE,
    FORMAT_NONE,
    FORMAT_NONE,
    /* 48: R8G8 */
    FORMAT_R8G8_UINT,
    FORMAT_R8G8_UNORM,
    FORMAT_R8G8_UINT,
    FORMAT_R8G8_SNORM,
    FORMAT_R8G8_SINT,
    /* 53: R16 */
    FORMAT_R16_UINT,
    FORMAT_R16_FLOAT,
    FORMAT_R16_UNORM,
    FORMAT_R16_UNORM,
    FORMAT_R16_UINT,
    FORMAT_R16_SNORM,
    FORMAT_R16_SINT,
    /* 60: R8 */
    FORMAT_R8_UINT,
    FORMAT_R8_UNORM,
    FORMAT_R8_UINT,
    FORMAT_R8_SNORM,
    FORMAT_R8_SINT,
    /* 65: A8 */
    FORMAT_A8_UNORM,
    /* 66: R1: none */
    FORMAT_NONE,
    /* 67: R9G9B9E5 */
    FORMAT_R9G9B9E5_FLOAT,
    /* 68: R8G8_B8G8 and G8R8_G8B8 */
    FORMAT_R8G8_B8G8_UNORM,
    FORMAT_G8R8_G8B8_UNORM,
    /* 70: BC1 */
    FORMAT_BC1_UNORM,
    FORMAT_BC1_UNORM,
    FORMAT_BC1_SRGB,
    /* 73: BC2 */
    FORMAT_BC2_UNORM,
    FORMAT_BC2_UNORM,
    FORMAT_BC2_SRGB,
    /* 76: BC3 */
    FORMAT_BC3_UNORM,
    FORMAT_BC3_UNORM,
    FORMAT_BC3_SRGB,
    /* 79: BC4 */
    FORMAT_BC4_UNORM,
    FORMAT_BC4_UNORM,
    FORMAT_BC4_SNORM,
    /* 82: BC5 */
    FORMAT_BC5_UNORM,
    FORMAT_BC5_UNORM,
    FORMAT_BC5_SNORM,
    /* 85: B5G6R5 and B5G5R5A1 */
    FORMAT_B5G6R5_UNORM,
    FORMAT_B5G5R5A1_UNORM,
    /* 87: B8G8R8A8 and B8G8R8X8 */
    FORMAT_B8G8R8A8_UNORM,
    FORMAT_B8G8R8X8_UNORM,
    /* 89: the biased R10G10B10: none */
    FORMAT_NONE,
    /* 90: B8G8R8A8 and B8G8R8X8 */
    FORMAT_B8G8R8A8_SRGB,
    FORMAT_B8G8R8A8_SRGB,
    FORMAT_B8G8R8X8_SRGB,
    FORMAT_B8G8R8X8_SRGB,
    /* 94: BC6H */
    FORMAT_BC6H_UNORM,
    FORMAT_BC6H_UNORM,
    FORMAT_BC6H_SNORM,
    /* 97: BC7 */
    FORMAT_BC7_UNORM,
    FORMAT_BC7_UNORM,
    FORMAT_BC7_SRGB,
};

Format012fd300 surfaceFormatWord(u32 format) /* derived name */
{
    return D_5adab00[format];
}
