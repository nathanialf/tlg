/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_object016bdaa8.h"

/* derived names: the renderer (the object at 0x5835fb0) as far as the
 * constructor reads it: its device at +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* inlined in the creator: EffectRenderer built from the name (its base's
 * constructor 0xc55320 out of line, `alive` 1), the vptr, the constants and
 * the two vectors cleared (three 32-byte stores from +0x240), the scale
 * zero, frequency 2, persistence 4 and octave 3, the flags set to 0x10,
 * then, where the renderer exists, the 64-byte constant buffer made from
 * its device, read before the description is built (0xe5adbd to 0xe5ae60) */
inline Object016bdaa8::Object016bdaa8(const Name &name)
    : Object016d0708(name), constants(), offset(), speed(), scale(), frequency(2.0f),
      persistence(4.0f), octave(3)
{
    flags = 0x10;
    if (D_5835fb0) {
        JsDevice *device = D_5835fb0->unknown2c8;
        JsBufferDesc desc;
        desc.ByteWidth = 64;
        desc.Usage = JS_USAGE_DEFAULT;
        desc.BindFlags = 4;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        FUN_012ff2f0(device, &desc, 0, &constants.buffer);
    }
}

/* derived name: the creator of Object016bdaa8 (UnderwaterPostEffect; the
 * creator shape: the first argument is not used) */
Object016b85e0 *FUN_00e5acb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bdaa8));
    D_59458a4.lock();
    D_59458a8 = D_598cf20;
    return new (memory) Object016bdaa8(name);
}
