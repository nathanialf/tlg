/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"
#include "tlg_game_object016c3be0.h"

/* derived names: the resource's render target for a mip level and a run of
 * slices: level 0 the resource's own target, another level a target made
 * over the texture's surface there (its failure leaves the target as it
 * is) with the resource's memory as its base address and, when the
 * resource has one, its cmask with fast clears; then the slices */
// NONMATCHING: 377/482 at 1975 bytes against 1978 in a mini with JsRenderTargetView.cpp,
// leaf_012fcfd0.cpp, leaf_00d6fa40.cpp and leaf_012fd020.cpp (FUN_012fd020 must be defined for
// its readnone: the base keeps the attributes word in r13d across its call). Left: (1) the base
// has no `mov rax, r14` before the epilogue: the sret is gone, as ArgumentPromotion strips it
// from a function of local linkage whose uses are all direct calls (cookbook 7569): a `static`
// function in its callers' unit, JsRenderTargetView.cpp (emitted after the unit's functions:
// 0x131fea0 lies after 0x131f630, 0x131f910 and the destructors). Written so (round 1788D,
// d1788/i1/JsRenderTargetView.c6.cpp, reading the resource through four getters): the rax copy
// goes, but the unit's inliner then inlines the level-0 call (FUN_0131f630 1009 bytes for 730),
// which the base keeps out of line: the cost of the level-0 path in the base is above the
// threshold for a reason not found. (2) the count's reload (rbp-0xb8) once at the join for the
// base's one in each arm; (3) the kind and the table load in edx/ecx swapped (0x13201cd);
// (4) the entry's loads of +0x7c and +0x74 in the other order (0x131fed3).
RenderTarget0149a070 Object016c3be0::FUN_0131fea0(u32 mipSlice, u32 firstSlice,
                                                  u32 sliceCount) const
{
    RenderTarget0149a070 renderTarget;
    if (mipSlice == 0) {
        renderTarget = target;
    } else {
        renderTarget.initFromTexture(&textureRegs70, mipSlice);
        if (entry58) {
            renderTarget.setAddresses(entry30, entry58, 0);
            renderTarget.setCmaskFastClearEnable(true);
        } else {
            renderTarget.setBaseAddress(entry30);
            renderTarget.setCmaskFastClearEnable(false);
        }
    }
    renderTarget.setArrayView(firstSlice, firstSlice + sliceCount - 1);
    return renderTarget;
}
