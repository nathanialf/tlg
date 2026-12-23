/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_game_effectrenderer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the two objects slot 11 reads through what the class
 * owns: a shader at +0x20 of the first, a view at +0x28 of the second
 * (bound as stage 0's first shader resource) */
struct Shader00e59f80 /* derived name */
{
    u8 unknown0[0x20];
    void *shader; /* +0x20 */
};

struct Source00e59f80 /* derived name */
{
    u8 unknown0[0x28];
    JsShaderResourceView *value; /* +0x28 */
};

/* derived names: what the class below owns at +0x258 (deleted by its
 * destructor's body) */
struct Data00e59700 /* derived name */
{
    Shader00e59f80 *shader; /* +0x0 */
    Source00e59f80 *source; /* +0x8 */
};

/* derived names: the object the class holds at +0x240: slot 11 hands the
 * context its word at +0x44 with the shader and draws its count at +0x48 */
class Mesh00e59f80 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x44 - 0x24];
    u32 unknown44; /* +0x44 */
    u32 count;     /* +0x48 */
};

/* derived names: the class whose vtable is at 0x16bd9c8
 * (config/vtables.derived.base.txt), registered as "LightShaftEffect" (type
 * record 0x598cdc0, 0x270 bytes, parent "EffectRenderer", two
 * "StreamBuffer" fields at +0x240 and +0x248 and a "Texture" at +0x250:
 * regs.txt): three counted references and an owned object at +0x258. Its
 * destructor deletes the owned object, the references are released last to
 * first, then the base's destructor FUN_00c55550 runs as a tail call.
 * FUN_00e598c0, slot 1, is the deleting destructor. */
class Object016bd9c8 : public EffectRenderer /* derived name */
{
  public:
    /* inlined in the creator FUN_00e58c10: the two buffers cleared, the
     * texture the game's default (its +0x38's +0x30) with a reference
     * taken, the owned object cleared, then the flags (0xe58d2f..0xe58d96) */
    Object016bd9c8(const Name &name)
        : EffectRenderer(name), held240(), held248(),
          held250(D_5938c40->unknown38->textures.whiteTexture.get()), data258(0)
    {
        flags |= 9;
    }

    virtual ~Object016bd9c8();
    virtual void slot10(); /* derived name; FUN_00e598e0, not traced */
    virtual void slot11(); /* derived name; FUN_00e59f80 */

  private:
    Ref00503fb0<Mesh00e59f80> held240;   /* +0x240 */
    Ref00503fb0<Object016b9108> held248; /* +0x248 */
    Ref00503fb0<Object00d6eeb0> held250; /* +0x250 */
    Data00e59700 *data258;               /* +0x258 */
    u8 unknown260[0x10];                 /* the rest of the 0x270 bytes; not traced */
};

Object016bd9c8::~Object016bd9c8()
{
    delete data258;
}

/* derived names: the renderer (the object at 0x5835fb0): its device context
 * at +0x2d8, a value at +0x3c0 slot 11 compares with the one it last saw,
 * and the states, shader and targets it sets when they differ */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x3c0 - 0x2e0];
    u64 unknown3c0; /* +0x3c0 */
    u8 unknown3c8[0x788 - 0x3c8];
    JsUnknown *target788; /* +0x788 */
    u8 unknown790[0xbc8 - 0x790];
    JsUnknown *targetbc8; /* +0xbc8 */
    u8 unknownbd0[0x3ca0 - 0xbd0];
    JsUnknown *blendState3ca0; /* +0x3ca0 */
    u8 unknown3ca8[0x3d48 - 0x3ca8];
    void *shader3d48; /* +0x3d48 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: the renderer's value at +0x3c0 when slot 11 last set its
 * shared state (0x598cdc8, read and written by slot 11 only) */
static u64 D_598cdc8;

/* derived name: the context's draw of `count` vertices from `start` */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);
/* derived name: the renderer's texture for the asset (leaf_00dfa570.cpp) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Object00d6eeb0 *asset);

/* FUN_00e59f80, slot 11: the topology 4, the blend state at +0x3ca0 with a
 * factor of 1 and every sample, the shader at +0x3d48 and the targets at
 * +0x788 and +0xbc8 set once for each value of the renderer's +0x3c0; then,
 * with an owned object and bit 0 of +0x24, its shader with the mesh's word,
 * its pointer, the texture of the asset at +0x250, a draw of the mesh's
 * count, and the two pointers cleared again */
void Object016bd9c8::slot11()
{
    JsDeviceContext *context = D_5835fb0->context;
    if (D_598cdc8 != D_5835fb0->unknown3c0) {
        D_598cdc8 = D_5835fb0->unknown3c0;
        context->setTopology(4);
        const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        D_5835fb0->context->setBlendState(D_5835fb0->blendState3ca0, factor, 0xffffffff);
        D_5835fb0->context->setShader68(D_5835fb0->shader3d48);
        context->setUnknown4698(D_5835fb0->target788);
        context->setUnknown4690(D_5835fb0->targetbc8);
    }
    Data00e59700 *data = data258;
    const int visible = unknown24 & 1; /* derived name */
    if (!data || !visible)
        return;
    context->setShader70(data->shader->shader, held240.get()->unknown44, 0);
    context->setShaderResource(0, 0, data->source->value);
    Object016b7840 *texture = FUN_00bafb90(D_5835fb0, held250.get());
    context->setUnknown980(texture ? texture->shared48 : 0);
    FUN_01312480(context, held240.get()->count, 0);
    context->setShaderResource(0, 0, nullptr);
    context->setUnknown980(nullptr);
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x598cdc0]; mov [0x59458a8], rax` before the
 * constructor's call, 0xe58d00); registered as "LightShaftEffect" */
extern Type059458a8 *D_598cdc0;

/* derived name: the creator of Object016bd9c8, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x270 bytes
 * allocated, the creation lock taken, the type's record left, and the object
 * constructed in place (0xc55320 called, the rest inlined) */
Object016b85e0 *FUN_00e58c10(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bd9c8));
    D_59458a4.lock();
    D_59458a8 = D_598cdc0;
    return new (memory) Object016bd9c8(name);
}
