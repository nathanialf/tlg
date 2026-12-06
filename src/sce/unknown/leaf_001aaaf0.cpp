/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* derived names: the block measured (FUN_001a44e0) and its words, the
 * measure's and the packed bytes kept in `self` (tlg_sce_surface.h) */
int FUN_001aaaf0(Object001aaaf0 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    if (!params)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    self->unknown0 = params->unknown4;
    self->tileMode = params->tileMode;
    self->unknown8 = info.unknown18;
    self->width = params->width;
    self->height = params->height;
    self->depth = params->depth;
    self->bits = params->bits;
    self->height1c = info.height;
    self->unknown20 = info.unknown8;
    self->pitch = info.pitch;
    if (self->bits == 1) {
        self->bits = 8;
        const u32 width = (self->width + 7) / 8;
        self->width = width ? width : 1;
        const u32 pitch = (self->pitch + 7) / 8;
        self->pitch = pitch ? pitch : 1;
    }
    self->bytes = (self->width * self->height * self->depth * self->bits + 7) / 8;
    self->size = static_cast<u32>(info.size);
    return 0;
}
