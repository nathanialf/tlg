/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_format012fd300.h"
#include "tlg_sce_surface.h"

unsigned FUN_012fd320(const Format012fd300 *format); /* derived name */

/* derived names: measures a 2D surface of a tile mode and format: the
 * parameter block holds the width and height, a depth and fragment count of
 * 1, flags 0x40, the format's bits per element (FUN_012fd320 over
 * FUN_012fd360's count) and whether the format is compressed (a count above
 * 1); FUN_001a44e0 fills the result, and the size times `slices`, the
 * alignment, the pitch and the height are stored where asked. Returns
 * FUN_001a44e0's result. */
int FUN_001a61e0(u64 *size, u32 *alignment, u32 *pitch, u32 *height, u32 width, u32 rows,
                 u32 slices, u32 tileMode, Format012fd300 format) /* derived name */
{
    SurfaceParams001aebe0 params;
    memset(&params, 0, sizeof(params));
    params.bits = FUN_012fd320(&format) / FUN_012fd360(&format);
    params.compressed = FUN_012fd360(&format) > 1;
    params.unknown2d = 0;
    params.height = rows;
    params.tileMode = tileMode;
    params.width = width;
    params.depth = 1;
    params.fragments = 1;
    params.pitch = 0;
    params.level = 0;
    params.slice = 0;
    params.flags = 0x40;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, &params);
    if (size)
        *size = (u64)slices * info.size;
    if (alignment)
        *alignment = info.alignment;
    if (pitch)
        *pitch = info.pitch;
    if (height)
        *height = info.height;
    return result;
}
