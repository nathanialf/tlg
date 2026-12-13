/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_member00e57ec0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_shared.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived name: the object at +0x30 of the record below, its view at
 * +0x48 bound by slot 11 as stage 1's first shader resource */
struct View00e58a70 /* derived name */
{
    u8 unknown0[0x48];
    JsShaderResourceView *value; /* +0x48 */
};

/* derived name: the record the object owns at +0x320: two references to
 * 64-bit-counted objects at +0x10 and +0x28, dropped last first when the
 * destructor (FUN_00e580b0) deletes it, and a pointer at +0x30 (slot 11);
 * the rest not traced */
struct Record00e580b0 /* derived name */
{
    u8 unknown0[0x10];
    SharedRef00901550<JsUnknown> shared10; /* +0x10 */
    u8 unknown18[0x10];
    SharedRef00901550<JsBuffer> shared28; /* +0x28: slot 11's constant buffer */
    View00e58a70 *view30;                 /* +0x30 */
};

/* derived name: a pointer that owns its object and deletes it when it goes
 * (0xe58142: `test rbx, rbx; je` around the record's teardown and operator
 * delete, after the member above it at +0x3b0 is released) */
template <class T> class Owned00e580b0 /* derived name */
{
  public:
    Owned00e580b0() : object(0) {}

    ~Owned00e580b0()
    {
        delete object;
    }

    T *operator->() const
    {
        return object;
    }

  private:
    T *object;
};

/* derived names: the class whose vtable is at 0x16bd958
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e57ec0
 * and its complete destructor FUN_00e580b0), a scene node
 * (Object016b85e0); FUN_00e57d60 makes one (0x3e0 bytes) for the type
 * registry. The constructor sets its parameters: the flags at +0x238 (bits
 * 0 and 3 set last, after the reference), colours, vectors and floats, and
 * the counted reference at +0x3b0 to the object the global record's
 * member at +0x38 holds at +0x30. The fields the constructor leaves alone
 * are not traced. */
/* derived names: the node with flags at +0x238 and the int at +0x23c that
 * Object016bd958 and its siblings (the classes FUN_00c2a730, FUN_00814b80
 * and FUN_00e5a170 build: 0 and 1 stored, bits set in the flags by the
 * derived constructor's body) share: their stores come before the derived
 * vptr's (`mov dword [rbx+0x238], 0; mov dword [rbx+0x23c], 1; mov [rbx],
 * rax`), its own vptr store removed as dead. Its vtable is not referenced
 * by any byte and not traced. */
class FlaggedNode00e57ec0 : public Object016b85e0 /* derived name */
{
  public:
    FlaggedNode00e57ec0(const Name &name) : Object016b85e0(name), flags(0), unknown23c(1) {}

    virtual ~FlaggedNode00e57ec0() {}

  protected:
    u32 flags;      /* +0x238 */
    int unknown23c; /* +0x23c */
};

class Object016bd958 : public FlaggedNode00e57ec0 /* derived name */
{
  public:
    Object016bd958(const Name &name);
    virtual ~Object016bd958();
    virtual void slot10(); /* derived name; FUN_00e581f0, not traced */
    virtual void slot11(); /* derived name; FUN_00e58a70 */

  private:
    u8 unknown240[0x10];
    Float4 unknown250; /* +0x250 */
    Float4 unknown260; /* +0x260 */
    Float4 unknown270; /* +0x270 */
    u8 unknown280[0x10];
    float unknown290;  /* +0x290 */
    Float4 unknown294; /* +0x294 */
    float unknown2a4;  /* +0x2a4 */
    float unknown2a8;  /* +0x2a8 */
    float unknown2ac;  /* +0x2ac */
    u8 unknown2b0[0x30];
    Float4 unknown2e0; /* +0x2e0 */
    u8 unknown2f0[0x10];
    Float4 unknown300;                    /* +0x300 */
    Member00e57ec0 unknown310;            /* +0x310: not stored by the constructor */
    Owned00e580b0<Record00e580b0> record; /* +0x320 */
    u8 unknown328[0x8];
    int unknown330;          /* +0x330 */
    Color00c8abb0 colour334; /* +0x334 */
    u8 unknown33c[0x4];
    Float4 unknown340;       /* +0x340 */
    Color00c8abb0 colour350; /* +0x350 */
    Color00c8abb0 colour358; /* +0x358 */
    Float4 unknown360;       /* +0x360 */
    float unknown370;        /* +0x370 */
    float unknown374;        /* +0x374 */
    float unknown378;        /* +0x378 */
    u8 unknown37c[0x4];
    Float4 unknown380; /* +0x380 */
    Float4 unknown390; /* +0x390 */
    float unknown3a0;  /* +0x3a0 */
    float unknown3a4;  /* +0x3a4 */
    float unknown3a8;  /* +0x3a8 */
    u8 unknown3ac[0x4];
    Ref00503fb0<Object00d6eeb0> held; /* +0x3b0 */
    float unknown3b8;                 /* +0x3b8 */
    u8 unknown3bc[0x4];
    Float4 unknown3c0; /* +0x3c0 */
    float unknown3d0;  /* +0x3d0 */
};

/* FUN_00e57ec0 */
// NONMATCHING: 52/75 at 506 against 493 in a mini (this unit, member00e57ec0.cpp,
// leaf_00c55320.cpp, leaf_0139e0d0.cpp; round 1808B). The zero Float4 at +0x300 is stored in
// field order (0xe57f72) since the member at +0x310 has its constructor out of line (the call
// ends MemCpyOpt's scan at the unit stage). Two classes left: (2) +0x3a0 and +0x3a4
// merged into one movabs where the base stores +0x3a0 alone and +0x3a4/+0x3a8 as one qword
// (an i64 store or a copy at +0x3a4 in the original: a separate store sequence); (3) the
// flags' `|= 9` is taken by load PRE at the link (`mov eax, 9` on the null path) where the
// base keeps `or byte [rbx+0x238], 9`: memdep's 100-instruction block scan
// (MemoryDependenceAnalysis.cpp:52) finds the zero store here (94 instructions) and not in
// the base, so the base's entry block holds at least six instructions more at the link.
Object016bd958::Object016bd958(const Name &name)
    : FlaggedNode00e57ec0(name), unknown250(0.8f, 0.81f, 1.0f, 1.0f),
      unknown260(1.0f, 1.0f, 0.0f, 1.0f), unknown270(0.2f, 0.3f, 0.42f, 1.0f), unknown290(70.0f),
      unknown294(128.0f, 25.0f, 0.0f, 3.0f), unknown2a4(4.0f), unknown2a8(5.0f), unknown2ac(0.0f),
      unknown2e0(0.1f, 0.0f, 0.0f, 0.0f), unknown300(0.0f, 0.0f, 0.0f, 0.0f), unknown330(0),
      colour334(0xcc, 0xcc, 0xff, 0xff, 1.0f), unknown340(1.0f, 1.0f, 0.0f, 1.0f),
      colour350(0x33, 0x4c, 0x6b, 0xff, 1.0f), colour358(0xae, 0xbb, 0xc3, 0xff, 1.0f),
      unknown360(0.0f, 70.0f, 128.0f, 25.0f), unknown370(3.0f), unknown374(4.0f), unknown378(8.0f),
      unknown380(-0.25f, -0.35f, 0.9f, 0.0f), unknown390(4.5f, 1.5f, 1.0f, 0.0f), unknown3a0(0.32f),
      unknown3a4(20.0f), unknown3a8(2.0f), held(D_5938c40->unknown38->unknown30), unknown3b8(0.01f),
      unknown3c0(1.0f, 0.0f, 0.0f, 0.0f), unknown3d0(0.1f)
{
    flags |= 9;
}

/* FUN_00e580b0: the complete destructor: the reference at +0x3b0 is
 * released, then the owned record deleted, then Object016b85e0's destructor
 * as a tail call (FlaggedNode00e57ec0's is empty). The destructor is the
 * class's key function, so this file emits the vtable; FUN_00e581d0 is the
 * deleting one. */
Object016bd958::~Object016bd958() {}

/* derived names: the renderer (the object at 0x5835fb0): its device context
 * at +0x2d8 and the states, shaders and targets slot 11 draws with */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x778 - 0x2e0];
    JsUnknown *target778; /* +0x778 */
    u8 unknown780[0xbb8 - 0x780];
    JsUnknown *targetbb8; /* +0xbb8 */
    u8 unknownbc0[0x3c80 - 0xbc0];
    JsUnknown *blendState3c80; /* +0x3c80 */
    u8 unknown3c88[0x3d38 - 0x3c88];
    void *shader3d38; /* +0x3d38 */
    u8 unknown3d40[0x3fe8 - 0x3d40];
    void *shader3fe8; /* +0x3fe8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: the context's draw of `count` vertices from `start` */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* FUN_00e58a70, slot 11: a full-screen pass as FUN_00e5ab20's: the blend
 * state at +0x3c80 with a factor of 1 and every sample, the shaders at
 * +0x3fe8 and +0x3d38, the topology 5 (a strip), the record's object at
 * +0x28 (stage 1's constant buffer 10) and its view's view (stage 1's
 * first shader resource), the targets at +0x778 and +0xbb8, a draw of
 * four vertices, and both pointers cleared again */
void Object016bd958::slot11()
{
    JsDeviceContext *context = D_5835fb0->context;
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    context->setBlendState(D_5835fb0->blendState3c80, factor, 0xffffffff);
    D_5835fb0->context->setShader70(D_5835fb0->shader3fe8, 0x10, 0);
    D_5835fb0->context->setTopology(5);
    D_5835fb0->context->setShader68(D_5835fb0->shader3d38);
    JsBuffer *buffer = record->shared28.get();
    JsShaderResourceView *view = record->view30->value;
    context->setConstantBuffer(1, 10, buffer);
    context->setUnknown980(view);
    context->setUnknown4698(D_5835fb0->target778);
    context->setUnknown4690(D_5835fb0->targetbb8);
    FUN_01312480(context, 4, 0);
    context->setConstantBuffer(1, 10, nullptr);
    context->setUnknown980(nullptr);
}
