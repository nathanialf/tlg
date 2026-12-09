/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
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

/* derived names: the constants slot 11 sends before its draw (0x30 bytes):
 * the point, the two sizes, the camera's aspect, a one and a colour */
struct Constants00e5af60 { /* derived name */
    Vec4 position;         /* +0x0 */
    float width;           /* +0x10 */
    float height;          /* +0x14 */
    float aspect;          /* +0x18 */
    float one;             /* +0x1c */
    float color[3];        /* +0x20 */
};

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16bdaa8 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00e5acb0): it stores the vtable, the constants' buffer reference at
 * +0x270 releases its object and clears the pointer, then it tail-calls its
 * base's destructor Object016b85e0's (0xc55550). FUN_00e5af00, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. The members are slot 11's. */
class Object016bdaa8 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016bdaa8();
    virtual void slot10(); /* derived name; 0x1af750, the empty body */
    virtual void slot11(); /* derived name; FUN_00e5af60 */

  private:
    u8 unknown238[0x8];
    JsConstants<Constants00e5af60> constants; /* +0x240: its buffer at +0x270 */
    Vec4 position;                            /* +0x280 */
    Vec4 velocity;                            /* +0x290 */
    float width;                              /* +0x2a0 */
    float height;                             /* +0x2a4 */
    float color[3];                           /* +0x2a8 */
};

Object016bdaa8::~Object016bdaa8() {}

/* FUN_00e5af60, slot 11: when bit 0 of +0x24 is set and the sizes' product
 * is not zero, the point moves by the velocity over the frame's time
 * (+0x19c of the object at 0x5938c40), the constant buffer is bound as
 * slot 12 of stages 0 and 1, the constants (the point, the sizes, the
 * focus camera's aspect, 1, the colour) are sent through it, the targets at
 * +0x798 and +0xbd8 set, and three vertices drawn */
void Object016bdaa8::slot11()
{
    if (!(unknown24 & 1) || width * height == 0.0f)
        return;
    position = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(D_5938c40->unknown19c), velocity), position);
    JsDeviceContext *context = D_5835fb0->context;
    JsBuffer *buffer = constants.getBuffer();
    context->setConstantBuffer(0, 12, buffer);
    context->setConstantBuffer(1, 12, buffer);
    constants.data.position = position;
    constants.data.width = width;
    constants.data.height = height;
    constants.data.aspect = static_cast<Projector *>(D_5938c40->world->focus2c8.get())->aspect;
    constants.data.one = 1.0f;
    constants.data.color[0] = color[0];
    constants.data.color[1] = color[1];
    constants.data.color[2] = color[2];
    constants.update(context);
    Object05835fb0 *renderer = D_5835fb0;
    context->setUnknown4698(renderer->target798);
    context->setUnknown4690(renderer->targetbd8);
    FUN_01312480(context, 3, 0);
}
