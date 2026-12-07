/* src/include/tlg_game_jsrender.h: what the render's contexts share: the
 * binding counts their checks compare against (each from its `cmp`, named by
 * the checks' conditions) and the bound objects, named by their own source
 * files (JsBuffer.cpp, JsSamplerState.cpp, JsShaderResourceView.cpp,
 * JsUnorderedAccessView.cpp). */
#ifndef TLG_GAME_JSRENDER_H
#define TLG_GAME_JSRENDER_H

#include <float.h>

#include "tlg_types.h"

#include "tlg_game_jsunorderedaccessview.h"
#include "tlg_game_object0130acb0.h"

/* The render's boolean, as a check's condition spells it (0x1303110). */
#define FALSE 0

/* The binding counts the checks compare against (each from its `cmp`). */
enum {
    JS_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT = 15, /* 0x13003f6 */
    JS_COMMONSHADER_SAMPLER_SLOT_COUNT = 16,             /* 0x13005f6 */
    JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT = 128,     /* 0x1300806 */
    JS_PS_CS_UAV_REGISTER_COUNT = 8,                     /* 0x1300b2a */
};

/* The Gnmx library's constant update engine's resource count, as
 * CSSetShaderResources's check names it. */
namespace sce
{
namespace Gnmx
{
namespace LightweightConstantUpdateEngine
{
const int kMaxResourceCount = 128; /* 0x1300a28; the name is the check's string at 0x15cbf2e */
}
} // namespace Gnmx
} // namespace sce

class JsBuffer;
class JsSamplerState;
class JsUnknown;

/* derived names: what a sampler state is made from, laid out as Direct3D
 * 11's D3D11_SAMPLER_DESC (0x34 bytes: the filter, the three address
 * modes, the mip level bias, the anisotropy, the comparison, the border
 * colour, the level range), the render's own values in the fields (filters
 * 0, 7, 8 and 16, addresses 0 to 2, comparisons 1 and 4); the border colour
 * white and the lowest level unbounded at every maker FUN_00bc0830 calls */
struct JsSamplerDesc { /* derived name */

    JsSamplerDesc(int filter, int address, float mipLodBias, u32 maxAnisotropy, int comparisonFunc,
                  float maxLod)
    {
        this->filter = filter;
        addressU = address;
        addressV = address;
        addressW = address;
        this->mipLodBias = mipLodBias;
        this->maxAnisotropy = maxAnisotropy;
        this->comparisonFunc = comparisonFunc;
        borderColor[0] = 1.0f;
        borderColor[1] = 1.0f;
        borderColor[2] = 1.0f;
        borderColor[3] = 1.0f;
        minLod = -FLT_MAX;
        this->maxLod = maxLod;
    }

    int filter;         /* +0x0 */
    int addressU;       /* +0x4 */
    int addressV;       /* +0x8 */
    int addressW;       /* +0xc */
    float mipLodBias;   /* +0x10 */
    u32 maxAnisotropy;  /* +0x14 */
    int comparisonFunc; /* +0x18 */
    float borderColor[4];
    float minLod; /* +0x2c */
    float maxLod; /* +0x30 */
};

/* derived name: a sampler state made from the description, handed back
 * through the second argument (home JsSamplerState.cpp, beside the other
 * makers from 0x131f450 on); its result is not read by FUN_00bc0830 */
int FUN_01320fe0(const JsSamplerDesc *desc, JsUnknown **state); /* derived name */
class Object016c3be0;
class JsShaderResourceView;

#endif
