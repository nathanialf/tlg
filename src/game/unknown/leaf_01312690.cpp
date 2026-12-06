/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jstexture.h"

void FUN_00f1a460(const char *format, ...);

/* the subresources are copied by FUN_01312910, which takes them as the
 * texture class of tlg_game_jsdesc.h (the same objects) */
static inline Texture01307080 *asTexture(Object016c3be0 *resource) /* derived name */
{
    return reinterpret_cast<Texture01307080 *>(resource);
}

/* The reports name the method and its parameters. A buffer is copied
 * whole; a texture's subresources one by one, the index of a mip level of
 * an array slice the level plus the slice times the levels. */
// NONMATCHING: 166 instructions each in a probe, 3 differing and a jmp placed apart (round 1106S): the height and depth compares are
// `cmp [dst+0x184], eax` with the source's word loaded into eax in the base; written `src.X != dst.X` this
// folds the destination on the right (`cmp eax, [r12+0x184]`), written `dst.X != src.X` it loads the
// destination and folds the source (both compiled): the right operand's load always folds, so the base's
// source value is one whose load cannot fold (another use, or read in another block). And the error tail:
// the base lays the two reports' `lea rdi` apart with a `jmp` between them
void JsDeviceContext::CopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource)
{
    if (pDstResource == pSrcResource) {
        FUN_00f1a460("JsDeviceContext::CopyResource Error. pDstResource == pSrcResource\n");
        return;
    }
    if (pDstResource->state124 != pSrcResource->state124) {
        FUN_00f1a460("JsDeviceContext::CopyResource Error. Resrouce dimension is not same.\n");
        return;
    }
    switch (pDstResource->state124) {
    case JS_RESOURCE_DIMENSION_BUFFER: {
        JsBuffer *dst = static_cast<JsBuffer *>(pDstResource);
        JsBuffer *src = static_cast<JsBuffer *>(pSrcResource);
        if (dst->desc.ByteWidth != src->desc.ByteWidth) {
            FUN_00f1a460("JsDeviceContext::CopyResource Error. ByteWidth is not same.\n");
            return;
        }
        FUN_01312910(this, asTexture(pDstResource), 0, asTexture(pSrcResource), 0);
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE1D: {
        const JsTexture1DDesc &dst = static_cast<JsTexture1D *>(pDstResource)->desc;
        const JsTexture1DDesc &src = static_cast<JsTexture1D *>(pSrcResource)->desc;
        const u32 arraySize = dst.ArraySize;
        const u32 mipLevels = dst.MipLevels;
        if (dst.Width != src.Width || arraySize != src.ArraySize || mipLevels != src.MipLevels) {
            FUN_00f1a460("JsDeviceContext::CopyResource Error. Size is not same.\n");
            return;
        }
        for (u32 slice = 0; slice < arraySize; ++slice) {
            for (u32 level = 0; level < mipLevels; ++level) {
                u32 index = level + slice * mipLevels;
                FUN_01312910(this, asTexture(pDstResource), index, asTexture(pSrcResource), index);
            }
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE2D: {
        const Texture2DDesc01307080 &dst = static_cast<JsTexture2D *>(pDstResource)->desc;
        const Texture2DDesc01307080 &src = static_cast<JsTexture2D *>(pSrcResource)->desc;
        const u32 arraySize = dst.ArraySize;
        const u32 mipLevels = dst.MipLevels;
        if (dst.Width != src.Width || src.Height != dst.Height || arraySize != src.ArraySize ||
            mipLevels != src.MipLevels) {
            FUN_00f1a460("JsDeviceContext::CopyResource Error. Size is not same.\n");
            return;
        }
        for (u32 slice = 0; slice < arraySize; ++slice) {
            for (u32 level = 0; level < mipLevels; ++level) {
                u32 index = level + slice * mipLevels;
                FUN_01312910(this, asTexture(pDstResource), index, asTexture(pSrcResource), index);
            }
        }
        break;
    }
    case JS_RESOURCE_DIMENSION_TEXTURE3D: {
        const JsTexture3DDesc &dst = static_cast<JsTexture3D *>(pDstResource)->desc;
        const JsTexture3DDesc &src = static_cast<JsTexture3D *>(pSrcResource)->desc;
        const u32 mipLevels = dst.MipLevels;
        if (dst.Width != src.Width || src.Height != dst.Height || src.Depth != dst.Depth ||
            mipLevels != src.MipLevels) {
            FUN_00f1a460("JsDeviceContext::CopyResource Error. Size is not same.\n");
            return;
        }
        for (u32 level = 0; level < mipLevels; ++level)
            FUN_01312910(this, asTexture(pDstResource), level, asTexture(pSrcResource), level);
        break;
    }
    }
}
