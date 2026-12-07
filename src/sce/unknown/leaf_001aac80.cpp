/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* derived names: six wrappers that copy a whole image of a surface: each
 * builds the box from the origin to the surface's width, height and depth
 * and calls the copy that follows it (FUN_001aace0 and on: the surface, two
 * buffers passed through, the box, then the row pitch, the width, and the
 * slice pitch, width times height, as their last arguments), returning its
 * result. The three pairs read the extent at +0xc, +0x10 and +0x18 of the
 * three objects (tlg_sce_surface.h). */
int FUN_001aac80(const Object001aaaf0 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001aace0(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}

int FUN_001ab0a0(const Object001aaaf0 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001ab100(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}

int FUN_001aba90(const Object001ab450 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001abaf0(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}

int FUN_001ac170(const Object001ab450 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001ac1d0(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}

int FUN_001ad250(const Object001ac870 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001ad2b0(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}

int FUN_001ad630(const Object001ac870 *surface, void *destination,
                 const void *source) /* derived name */
{
    Box001aac80 box;
    box.left = box.top = box.front = 0;
    box.right = surface->width;
    box.bottom = surface->height;
    box.back = surface->depth;
    return FUN_001ad690(surface, destination, source, &box, surface->width,
                        surface->width * surface->height);
}
