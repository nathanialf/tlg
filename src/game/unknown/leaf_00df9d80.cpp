/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsdesc.h"
#include "tlg_game_object016bd480.h"
#include "tlg_libc.h"

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: a 160-byte buffer bound as constants (4) made into a
 * holder, its description set again for each */
static inline void makeConstants00df9d80(JsDevice *device, JsUnknown **buffer)
{
    JsBufferDesc desc;
    desc.ByteWidth = 160;
    desc.Usage = JS_USAGE_DEFAULT;
    desc.BindFlags = 4;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    FUN_012ff2f0(device, &desc, 0, buffer);
}

/* derived name: set up from a source (after the inlined constructor in
 * FUN_00d2dc80, FUN_00d418a0 and 0xd420f4): the second row is used when the
 * source's +0x40 has its +0x58; each record's buffer made, column by
 * column, the second row's only when used; the block at +0x450 zeroed */
void Object016bd480::FUN_00df9d80(Object016b8b70 *definition)
{
    JsDevice *device = D_5835fb0->unknown2c8;
    const Layer00df9d80 *layer = static_cast<Layer00df9d80 *>(definition->reference40.get());
    if (layer && layer->unknown58)
        unknown444 = 1;
    else
        unknown444 = 0;
    unknown440 = 0;
    unknown448 = 1;
    for (int i = 0; i < 3; ++i) {
        makeConstants00df9d80(device, &records20[0][i].shared);
        if (unknown444)
            makeConstants00df9d80(device, &records20[1][i].shared);
    }
    memset(unknown450, 0, sizeof(unknown450));
}
