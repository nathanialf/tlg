/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsdesc.h"
#include "tlg_game_member00e56c10.h"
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
// NONMATCHING: 517 bytes against 545 in a mini (this unit, member00e56c10.cpp, leaf_00c55320.cpp,
// leaf_0139e0d0.cpp; round 1808B): the memset of +0x240 (0x298) now comes before the stores of +0x920
// and the names as in the base (0xe56c58), the member at +0x4d8 having its constructor out of line (the
// call ends MemCpyOpt's scan at the unit stage). Left: (2) the constant
// stores from +0x4f0 merged from +0x4f8 in the base (+0x4f0 and +0x4f4 alone), from +0x4f0 here, and +0x8d4 /
// +0x8d8 not merged in the base; (3) the loop of 16 counts up from 0 in the base with the third row's own
// pointer, here from -0x40; registers (r15 for this, a frame of 0x28)
Object016bd8e8::Object016bd8e8(const Name &name)
    : Object016b85e0(name), unknown23c(1), unknown240(), unknown2b0(), unknown2c0(), unknown920(0)
{
    unknown238 = 16;
    unknown24 |= 0x800;
    unknown924 = 0.5f;
    unknown928 = 3.0f;
    unknown92c = 0.95f;
    unknown930 = -1;
    unknown8dc = 1.0f;
    const Vec4 colour = {32.0f, 3.0f, 0.2f, 1.0f};
    unknown4e0 = colour;
    unknown4f0 = 128.0f;
    unknown4f4 = 128.0f;
    unknown4f8 = 0.0f;
    unknown4fc = 0.0f;
    unknown500[0] = 32.0f;
    unknown500[1] = 3.0f;
    unknown500[2] = 0.2f;
    unknown500[3] = 1.0f;
    unknown510 = 2.0f;
    unknown514 = 0.0f;
    unknown518 = 0.0f;
    unknown51c = 0.0f;
    unknown520 = 128.0f;
    unknown524 = 128.0f;
    unknown528 = 0.0f;
    unknown52c = 0.0f;
    unknown530 = 4.0f;
    unknown534 = 1.0f;
    unknown538[0] = 0.0f;
    unknown538[1] = 0.0f;
    unknown538[2] = 0.0f;
    unknown538[3] = 0.0f;
    unknown548 = 0;
    unknown934 = 0.002f;
    unknown8d0 = 0xff377878;
    unknown8d4 = 1.4f;
    unknown8d8 = 0.01f;
    const Vec4 unit = {0.0f, 0.0f, 0.0f, 1.0f};
    for (int i = 0; i < 16; ++i) {
        unknown550[i] = unit;
        unknown650[i] = unit;
        unknown750[i] = colour;
        unknown850[i] = 0.0f;
        unknown890[i] = 0.0f;
        unknown8e0[i] = 1e9f;
    }
    unknown940 = 1;
    unknown938 = 0;
    if (D_5835fb0) {
        JsBufferDesc desc;
        desc.ByteWidth = 0x290;
        desc.Usage = JS_USAGE_DEFAULT;
        desc.BindFlags = 4;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        FUN_012ff2f0(D_5835fb0->unknown2c8, &desc, 0, &shared4d0);
        unknown2b0 = Vec4();
    }
}

Object016bd8e8::~Object016bd8e8() {}
