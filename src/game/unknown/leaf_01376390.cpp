/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constants01376390.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_jsunknown.h"
#include "tlg_game_object013752a0.h"
#include "tlg_libc.h"

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the view FUN_01376390 fills from the object */
struct View01376390 { /* derived name */
    u8 unknown0[0x4d0];
    float unknown4d0; /* +0x4d0: the field of view plus one */
    float unknown4d4; /* +0x4d4: 21.65 over the tangent of its half */
    u8 unknown4d8[0x4e8 - 0x4d8];
    float unknown4e8; /* +0x4e8 */
    float unknown4ec; /* +0x4ec */
    u8 unknown4f0[0x4f4 - 0x4f0];
    float unknown4f4; /* +0x4f4 */
    float unknown4f8; /* +0x4f8 */
    float unknown4fc; /* +0x4fc */
    float unknown500; /* +0x500 */
    float unknown504; /* +0x504 */
    u8 unknown508[0x55c - 0x508];

    /* the word and the pair handed in together (the pair's 8 bytes loaded
     * before the word's store: both arguments read first) */
    void set55c(Pair01376390 pair, u32 word) /* derived name */
    {
        unknown55c = word;
        unknown560 = pair;
    }

    u32 unknown55c;          /* +0x55c */
    Pair01376390 unknown560; /* +0x560 */
    u8 unknown568[0x5b0 - 0x568];
    Constants01376390 *constants; /* +0x5b0 */
};

struct Context01376390 { /* derived name */
    u8 unknown0[0x10];
    View01376390 *view; /* +0x10 */
    u8 unknown18[0x44 - 0x18];
    int unknown44; /* +0x44 */
    u8 unknown48[0x68 - 0x48];
    u32 unknown68; /* +0x68 */
};

/* derived names: one constant buffer of `size` bytes made in `buffer` (the
 * description's first 16 bytes one constant, the last 8 cleared) */
static void makeBuffer(JsDevice *device, unsigned size, JsUnknown **buffer) /* derived name */
{
    JsBufferDesc desc;
    desc.ByteWidth = size;
    desc.Usage = JS_USAGE_DEFAULT;
    desc.BindFlags = 4;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    FUN_012ff2f0(device, &desc, 0, buffer);
}

/* derived names: slot 9 of the vtable at 0x16cc478 and, through the thunk
 * 0x1374750 (this - 0x28), the base at +0x28's one slot: the object's
 * state handed to the context's view and its constant buffers made;
 * returns 1 */
int Object016cc478::FUN_01376390(Context01376390 *context)
{
    context->unknown44 = normalAngle != 0.0f || normalAngleRange != 0.0f;
    if (View01376390 *view = context->view) {
        view->set55c(unknown3b4, unknown3b0);
    }
    if (unknown384) {
        if (View01376390 *view = context->view) {
            view->unknown4f4 = rippleAttenRadius;
            view->unknown4f8 = rippleAttenRadiusMin;
            view->unknown4fc = rippleSpotPhi;
            view->unknown500 = rippleSpotPhiFalloff;
            view->unknown504 = rippleAttenMultiplier;
            view->unknown4e8 = rippleProjMinZ;
            view->unknown4ec = rippleProjMaxZ;
            float angle = rippleSpotPhi + 1.0f;
            view->unknown4d0 = angle;
            view->unknown4d4 = 21.65f / tanf(angle * 0.008726646f);
        }
    }
    Constants01376390 *constants = context->view->constants;
    constants->flags = unknown404;
    JsDevice *device = D_5835fb0->unknown2c8;
    if (!constants->surface.buffer)
        makeBuffer(device, sizeof(constants->surface.values), &constants->surface.buffer);
    if (!constants->block80.buffer)
        makeBuffer(device, sizeof(constants->block80.values), &constants->block80.buffer);
    if ((constants->flags & 1) && !constants->block120.buffer)
        makeBuffer(device, sizeof(constants->block120.values), &constants->block120.buffer);
    if ((constants->flags & 8) && !constants->frame.buffer)
        makeBuffer(device, sizeof(constants->frame.values), &constants->frame.buffer);
    if ((constants->flags & 0x10) && !constants->motion.buffer)
        makeBuffer(device, sizeof(constants->motion.values), &constants->motion.buffer);
    constants->changed[0] = 1;
    constants->changed[1] = 1;
    constants->changed[2] = 1;
    constants->changed[3] = 1;
    constants->surface.values.parameters.z = decayApply;
    constants->setSurface(constants->surface.values);
    context->unknown68 = unknown404;
    return 1;
}
