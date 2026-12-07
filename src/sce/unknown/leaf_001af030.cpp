/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

#include "tlg_game_surface001af030.h"

/* derived names: two surface copies over the whole surface: refuse a null
 * record with 0x80d30000, build the region from the origin to the record's
 * width, height and depth (+0x8, +0xc, +0x10), measured in blocks when the
 * record says its format is block compressed (the byte at +0x2c, the bits
 * of an element at +0x28: 1 a block of 8 elements across, 4 and 8 a block
 * of 4 by 4, 16 one element; any other refused), and hand the region with
 * its pitch and the size of one slice to FUN_001aed80 (FUN_001af030) or
 * FUN_001af110 (FUN_001af3c0), the region by address. */
/* derived name: the region of the whole surface, in blocks when compressed;
 * false for an element size it does not know */
static inline bool wholeSurface(Box001aac80 *region, const SurfaceParams001aebe0 *surface)
{
    region->left = region->top = region->front = 0;
    region->right = surface->width;
    region->bottom = surface->height;
    region->back = surface->depth;
    if (surface->compressed) {
        switch (surface->bits) {
        case 1:
            region->left = region->left / 8;
            region->right = (region->right + 7) / 8;
            break;
        case 4:
        case 8:
            region->left = region->left / 4;
            region->top = region->top / 4;
            region->right = (region->right + 3) / 4;
            region->bottom = (region->bottom + 3) / 4;
            break;
        case 16:
            break;
        default:
            return false;
        }
    }
    return true;
}

int FUN_001af030(void *destination, const void *source,
                 const SurfaceParams001aebe0 *surface) /* derived name */
{
    if (!surface)
        return 0x80d30000;
    Box001aac80 region;
    if (!wholeSurface(&region, surface))
        return 0x80d30000;
    return FUN_001aed80(destination, source, surface, &region, region.right,
                        region.right * region.bottom);
}

int FUN_001af3c0(void *destination, const void *source,
                 const SurfaceParams001aebe0 *surface) /* derived name */
{
    if (!surface)
        return 0x80d30000;
    Box001aac80 region;
    if (!wholeSurface(&region, surface))
        return 0x80d30000;
    return FUN_001af110(destination, source, surface, &region, region.right,
                        region.right * region.bottom);
}
