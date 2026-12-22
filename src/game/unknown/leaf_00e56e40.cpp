/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsdesc.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bd8e8.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"
#include "tlg_types.h"

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the constructor (FUN_00e56c10): the scene node's, then
 * the fields, the rows of 16, and while the object at 0x5835fb0 is there
 * a buffer of 0x290 bytes made at +0x4d0 */
Object016bd8e8::Object016bd8e8(const Name &name)
    : EffectRenderer(name), unknown240(), unknown2b0(), unknown2c0(), unknown920(0)
{
    flags = 16;
    unknown24 |= 0x800;
    interval = 0.5f;
    waveLifeTime = 3.0f;
    fadeout = 0.95f;
    primarySourceIndex = -1;
    primaryWaveRenderIntensity = 1.0f;
    primaryWave = Float4A(32.0f, 3.0f, 0.2f, 1.0f);
    primaryLuminosity = Float4A(128.0f, 128.0f, 0.0f, 0.0f);
    wave = Float4A(32.0f, 3.0f, 0.2f, 1.0f);
    damping = Float4A(2.0f, 0.0f, 0.0f, 0.0f);
    luminosity = Float4A(128.0f, 128.0f, 0.0f, 0.0f);
    screenDistort = Float4A(4.0f, 1.0f, 0.0f, 0.0f);
    unknown540 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    threshold = 0.002f;
    color = Color00c8abb0(0x37, 0x78, 0x78, 0xff, 1.4f);
    depthFadeLength = 0.01f;
    for (int i = 0; i < 16; ++i) {
        unknown550[i] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        sourcesPos[i] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        sourcesAttr[i] = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown850[i] = 0.0f;
        unknown890[i] = 0.0f;
        unknown8e0[i] = 1e9f;
    }
    depthTest = 1;
    unknown938 = 0;
    primaryDepthTest = 0;
    if (D_5835fb0) {
        JsDevice *device = D_5835fb0->unknown2c8;
        JsBufferDesc desc;
        desc.ByteWidth = 0x290;
        desc.Usage = JS_USAGE_DEFAULT;
        desc.BindFlags = 4;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        FUN_012ff2f0(device, &desc, 0, &shared4d0);
        unknown2b0 = Vec4();
    }
}

Object016bd8e8::~Object016bd8e8() {}
