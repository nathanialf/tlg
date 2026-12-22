/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* derived names: a depth stencil view kept in step with the depth surface it
 * draws to; slot 3 of the vtable at 0x16d7f28 (its pointer at 0x16d7f50),
 * stored by FUN_01304dd0 (home JsDepthStencilView.cpp), called by
 * FUN_013143e0. When the surface's serial at +0x160 is not the view's, the
 * surface's address at +0x30 becomes the depth read and write address of the
 * view's target and its byte at +0x148 flag 29 of the target's first word.
 * Returns the view's serial, as slot 3 of the render target view does
 * (FUN_01499f70). The other fields are not traced. */
struct DepthSurface01496af0 { /* derived name */
    u8 unknown0[0x30];
    void *address; /* +0x30 */
    u8 unknown38[0x110];
    bool unknown148; /* +0x148 */
    u8 unknown149[0x17];
    long serial; /* +0x160 */
};

struct DepthView01496af0 { /* derived name */
    u8 unknown0[0x30];
    DepthSurface01496af0 *surface; /* +0x30 */
    long serial;                   /* +0x38: the surface's serial last seen */
    u8 unknown40[0x18];
    DepthRenderTarget01499280 target; /* +0x58 */
};

long FUN_01496af0(DepthView01496af0 *self) /* derived name */
{
    if (self->serial != self->surface->serial) {
        self->target.setZReadAddress(self->surface->address);
        self->target.setZWriteAddress(self->surface->address);
        self->target.setFlag29(self->surface->unknown148);
        self->serial = self->surface->serial;
    }
    return self->serial;
}
