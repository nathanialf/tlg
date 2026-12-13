/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_creation.h"
#include "tlg_game_effectrenderer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_shared.h"
#include "tlg_lua_bindings.h"

/* derived names: what the owned object's first pointer leads to: the
 * shader FUN_00c2ec20 sets at +0x20 */
struct Program00c2cef0 { /* derived name */
    u8 unknown0[0x20];
    void *shader20; /* +0x20 */
};

/* derived names: the object the class below owns at +0x360, deleted by its
 * destructor: a pointer at +0 to its program, a shared object held at
 * +0x30; the other fields are not traced */
struct Owned00c2cef0 {
    Program00c2cef0 *program; /* +0x0 */
    u8 unknown8[0x28];
    SharedRef00901550<JsUnknown> shared30; /* +0x30 */
};

/* derived names: the class whose vtable is at 0x16b84f0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00c2a730
 * and its destructor FUN_00c2cef0), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down: counted
 * references at +0x248 to +0x268 and the owned object at +0x360. */
/* derived names: the object held at +0x250, read by FUN_00c2ec20: the
 * first vertex at +0x44 and the count of vertices drawn at +0x48 */
class Vertices00c2cef0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x44 - 0x24];
    u32 start44; /* +0x44 */
    u32 count48; /* +0x48 */
};

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00c2ec20 reads it: its device context at
 * +0x2d8, two targets at +0x768 and +0xba8, a blend state at +0x3c80 and
 * a shader at +0x3d40 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x768 - 0x2e0];
    JsUnknown *target768; /* +0x768 */
    u8 unknown770[0xba8 - 0x770];
    JsUnknown *targetba8; /* +0xba8 */
    u8 unknownbb0[0x3c80 - 0xbb0];
    JsUnknown *blendState3c80; /* +0x3c80 */
    u8 unknown3c88[0x3d40 - 0x3c88];
    void *shader3d40; /* +0x3d40 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: the renderer's texture for the asset (leaf_00dfa570.cpp) */
Object016b7840 *FUN_00bafb90(Object05835fb0 *renderer, Object00d6eeb0 *asset);
/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* registered as "RainEffect" (type record 0x5938af0, 0x3e0 bytes, parent
 * "EffectRenderer", the field names below: regs.txt) */
class Object016b84f0 : public EffectRenderer /* derived name */
{
  public:
    /* inlined in the creator FUN_00c2a730: the members in order, the texture
     * the game's default (its +0x38's +0x30) with a reference taken, then
     * the flags, the rain's length and the fade's distances in the body
     * (stored after the colours, 0xc2a940..0xc2a950) */
    Object016b84f0(const Name &name)
        : EffectRenderer(name), simFlags(0), held248(), held250(), held258(), held260(),
          held268(D_5938c40->unknown38->unknown30), owned360(0), boundPos(0.0f, 0.0f, -20.0f, 1.0f),
          boundSize(10.0f, 8.0f, 10.0f, 0.0f), randV_XZ{-0.1f, 0.1f}, randV_Y{-1.0f, -0.8f},
          rainMax(1000), rainNum(0), rainAlpha(0.0f), rainTime(5.0f), fadeTime(1.0f),
          nearColor(0xff, 0xff, 0xff, 0xff, 1.0f), farColor(0xff, 0xff, 0xff, 0xff, 1.0f)
    {
        flags |= 9;
        rainLength = 1.0f;
        fadeNear = 10.0f;
        fadeFar = 50.0f;
    }

    virtual ~Object016b84f0();
    virtual void slot10(); /* derived name; FUN_00c2d200 */
    virtual void draw();   /* derived name; FUN_00c2ec20 */

  private:
    u32 simFlags; /* +0x240 */
    u8 unknown244[0x4];
    /* the four registered "StreamBuffer" */
    Ref00503fb0<Object016b9108> held248;   /* +0x248 */
    Ref00503fb0<Vertices00c2cef0> held250; /* +0x250 */
    Ref00503fb0<Object016b9108> held258;   /* +0x258 */
    Ref00503fb0<Object016b9108> held260;   /* +0x260 */
    Ref00503fb0<Object00d6eeb0> held268;   /* +0x268: "Texture", drawn with */
    u8 unknown270[0xa4];
    float rainLength; /* +0x314 */
    float fadeNear;   /* +0x318 */
    float fadeFar;    /* +0x31c */
    u8 unknown320[0x40];
    Owned00c2cef0 *owned360; /* +0x360 */
    u8 unknown368[0x8];
    Float4A boundPos;        /* +0x370 */
    Float4A boundSize;       /* +0x380 */
    float randV_XZ[2];       /* +0x390 */
    float randV_Y[2];        /* +0x398 */
    int rainMax;             /* +0x3a0 */
    int rainNum;             /* +0x3a4 */
    float rainAlpha;         /* +0x3a8 */
    float rainTime;          /* +0x3ac */
    float fadeTime;          /* +0x3b0 */
    Color00c8abb0 nearColor; /* +0x3b4 */
    Color00c8abb0 farColor;  /* +0x3bc */
    u8 unknown3c4[0x1c];     /* the rest of the 0x3e0 bytes; not traced */
};

/* derived name: the complete destructor: the owned object is deleted (its
 * pointer is not cleared), then the members are released, last first, and
 * the base's destructor FUN_00c55550 runs as a tail call. FUN_00c2d1e0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016b84f0::~Object016b84f0()
{
    delete owned360;
}

/* derived name: slot 11, the draw: nothing for no vertices; else the
 * owned object's shader with the first vertex, the topology 2, the
 * renderer's blend state with a factor of 1 and every sample and its shader
 * at +0x3d40, the asset's texture's view at +0x980 of the context, the
 * renderer's targets at +0x768 and +0xba8, the draw, and the view cleared
 * again */
// NONMATCHING: 443 bytes against 422 (single unit): only D_5835fb0's reloads, the class of
// leaf_00e5ab20.cpp. The base reads it again after the calls (0xc2ecf5, 0xc2ed4d) but never after the
// context's stores; here it is an undefined external that every pointer store may reach, so it is
// read again before the blend state, the shader and the texture's call. Everything else is in order.
void Object016b84f0::draw()
{
    const u32 count = held250.get()->count48;
    if (!count)
        return;
    JsDeviceContext *context = D_5835fb0->context;
    context->setShader70(owned360->program->shader20, held250.get()->start44, 0);
    context->setTopology(2);
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    D_5835fb0->context->setBlendState(D_5835fb0->blendState3c80, factor, 0xffffffff);
    D_5835fb0->context->setShader68(D_5835fb0->shader3d40);
    Object016b7840 *texture = FUN_00bafb90(D_5835fb0, held268.get());
    context->setUnknown980(texture ? texture->shared48 : nullptr);
    context->setUnknown4698(D_5835fb0->target768);
    context->setUnknown4690(D_5835fb0->targetba8);
    FUN_01312480(context, count, 0);
    context->setUnknown980(nullptr);
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5938af0]; mov [0x59458a8], rax` before the
 * constructor's call, 0xc2a820); registered as "RainEffect" */
extern Type059458a8 *D_5938af0;

// NONMATCHING: 116/119 in a mini with leaf_0139e0d0.cpp (584 B both, round
// 1848E). One difference: the base stores rainLength alone and merges fadeNear
// with fadeFar (`mov dword [rbx+0x314], 0x3f800000` at 0xc2a946, `movabs rdx,
// 0x4248000041200000` stored at +0x318), ours merges rainLength with fadeNear
// and stores fadeFar alone. MergeConsecutiveStores walks up from fadeFar's
// store over stores of one memory type and pairs the two lowest (cookbook
// 2142), so in the base rainLength's store is not of the floats' type or
// alignment, or something not a store sits between it and fadeNear's.
// Assigned before `flags |= 9` (compiled) the pair is the base's but the
// flags' store goes after rainLength's, the base's order the other way.
/* derived name: the creator of Object016b84f0, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x3e0 bytes
 * allocated, the creation lock taken, the type's record left, and the object
 * constructed in place (0xc55320 called, the rest inlined) */
Object016b85e0 *FUN_00c2a730(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b84f0));
    D_59458a4.lock();
    D_59458a8 = D_5938af0;
    return new (memory) Object016b84f0(name);
}
