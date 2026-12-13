/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdaa8.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"

/* the type registered as "Projector" (FUN_00e10cd0 at 0xe1a02c: 0x430
 * bytes, parent "Entity"), the class of the world's focus when it is a
 * camera: "aspect" at +0x414 */
class Projector : public Object016b85e0
{
  public:
    u8 unknown238[0x414 - 0x238];
    float aspect; /* +0x414: "aspect" */
};

/* derived names: the renderer (the object at 0x5835fb0): its device context
 * at +0x2d8 and the targets slot 11 draws into */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x798 - 0x2e0];
    JsUnknown *target798; /* +0x798 */
    u8 unknown7a0[0xbd8 - 0x7a0];
    JsUnknown *targetbd8; /* +0xbd8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: the context's draw of `count` vertices from `start` */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived name: the complete destructor, slot 0 of the vtable at 0x16bdaa8:
 * it stores the vtable, the constants' buffer reference at +0x270 releases
 * its object and clears the pointer, then it tail-calls the destructor of
 * Object016b85e0 (0xc55550), EffectRenderer's own being inline and empty.
 * FUN_00e5af00, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016bdaa8::~Object016bdaa8() {}

/* FUN_00e5af60, slot 11: when bit 0 of +0x24 is set and the scale's product
 * is not zero, the offset moves by the speed over the frame's time
 * (+0x19c of the object at 0x5938c40), the constant buffer is bound as
 * slot 12 of stages 0 and 1, the constants (the offset, the scale, the
 * focus camera's aspect, 1, the frequency, persistence and octave) are sent through it, the targets at
 * +0x798 and +0xbd8 set, and three vertices drawn */
void Object016bdaa8::slot11()
{
    if (!(unknown24 & 1) || scale[0] * scale[1] == 0.0f)
        return;
    offset = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(D_5938c40->unknown19c), speed), offset);
    JsDeviceContext *context = D_5835fb0->context;
    JsBuffer *buffer = constants.getBuffer();
    context->setConstantBuffer(0, 12, buffer);
    context->setConstantBuffer(1, 12, buffer);
    constants.data.offset = offset;
    constants.data.scale[0] = scale[0];
    constants.data.scale[1] = scale[1];
    constants.data.aspect = static_cast<Projector *>(D_5938c40->world->Camera.get())->aspect;
    constants.data.one = 1.0f;
    constants.data.frequency = frequency;
    constants.data.persistence = persistence;
    constants.data.octave = octave;
    constants.update(context);
    Object05835fb0 *renderer = D_5835fb0;
    context->setUnknown4698(renderer->target798);
    context->setUnknown4690(renderer->targetbd8);
    FUN_01312480(context, 3, 0);
}
