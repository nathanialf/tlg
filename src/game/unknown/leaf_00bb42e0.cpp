/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived names: the constants FUN_00bb42e0 sends (0x80 bytes): two
 * rectangles (0, 0, 1, 1 each), a word, the value as a float, two words, a
 * matrix and a colour */
struct Constants00bb42e0 { /* derived name */
    float rects[8];
    u32 unknown20;
    float value;
    float unknown28;
    float unknown2c;
    float matrix[16];
    Vec4 color;
};

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00bb42e0 reads it: its device context at
 * +0x2d8, two targets at +0x6f8 and +0xaf8, the default constant buffer at
 * +0x2d80 and the constants at +0x4560 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x6f8 - 0x2e0];
    JsUnknown *target6f8; /* +0x6f8 */
    u8 unknown700[0xaf8 - 0x700];
    JsUnknown *targetaf8; /* +0xaf8 */
    u8 unknownb00[0x2d80 - 0xb00];
    JsBuffer *buffer2d80; /* +0x2d80 */
    u8 unknown2d88[0x4560 - 0x2d88];
    JsConstants<Constants00bb42e0> constants4560; /* +0x4560 */
};

/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: a strip of four vertices drawn with the texture in stage
 * 1's first resource, the two targets, and the constants (the rectangles,
 * the value, the matrix and the colour) in constant buffer 2 of stages 0
 * and 1, which get the renderer's default buffer again after it */
void FUN_00bb42e0(Object05835fb0 *renderer, void *texture, const float *matrix, const Vec4 *color,
                  int value) /* derived name */
{
    renderer->context->setUnknown4698(renderer->target6f8);
    renderer->context->setUnknown4690(renderer->targetaf8);
    renderer->context->setTopology(5);
    renderer->context->setUnknown980(texture);
    Constants00bb42e0 &constants = renderer->constants4560.data;
    constants.rects[0] = 0;
    constants.rects[1] = 0;
    constants.rects[2] = 1;
    constants.rects[3] = 1;
    constants.rects[4] = 0;
    constants.rects[5] = 0;
    constants.rects[6] = 1;
    constants.rects[7] = 1;
    constants.unknown20 = 0;
    constants.value = value;
    constants.unknown28 = 0;
    constants.unknown2c = 0;
    memcpy(constants.matrix, matrix, sizeof(constants.matrix));
    constants.color = *color;
    renderer->constants4560.update(renderer->context);
    JsBuffer *buffer = renderer->constants4560.getBuffer();
    renderer->context->setConstantBuffer(0, 2, buffer);
    renderer->context->setConstantBuffer(1, 2, buffer);
    FUN_01312480(renderer->context, 4, 0);
    renderer->context->setUnknown980(nullptr);
    JsDeviceContext *context = renderer->context;
    JsBuffer *defaultBuffer = renderer->buffer2d80;
    context->setConstantBuffer(0, 2, defaultBuffer);
    context->setConstantBuffer(1, 2, defaultBuffer);
}
