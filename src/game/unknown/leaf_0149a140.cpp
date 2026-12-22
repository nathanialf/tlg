/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"

/* The graphics library's depth target taking its depth and stencil
 * addresses (the setter names from their assertion messages), emitted out of
 * line here (called by FUN_01307080 and FUN_01320fe0): the depth address is
 * both the read and the write address, the stencil address likewise, each
 * checked to be 256-byte aligned by its setter (tlg_game_gnm.h). */
void DepthRenderTarget01499280::setAddresses(void *zAddr, void *stencilAddr)
{
    setZReadAddress(zAddr);
    setZWriteAddress(zAddr);
    setStencilReadAddress(stencilAddr);
    setStencilWriteAddress(stencilAddr);
}

/* derived name: the bytes of a depth target's tiles for the slices its view
 * gives (leaf_001a6330.cpp) */
int FUN_001a6330(u64 *size, u32 *alignment, u32 *pitch, u32 *height,
                 const DepthRenderTarget01499280 *target);

/* derived name: the bytes one slice of the target's tiles takes: the size
 * of a copy of it whose view is the slice 0 alone. No address of its own in
 * the base: the link inlines it in FUN_0131d690 (twice, 0x131d72b and
 * 0x131d781), whose first product is the slice by this size and only then by
 * the slices' count: a call's value when the unit ordered its factors */
u32 htileSliceSize(const DepthRenderTarget01499280 *target) /* derived name */
{
    DepthRenderTarget01499280 slice;
    u64 size = 0;
    slice = *target;
    slice.sliceView &= ~(0x7ffu | 0x7ffu << 13);
    FUN_001a6330(&size, 0, 0, 0, &slice);
    return static_cast<u32>(size);
}
