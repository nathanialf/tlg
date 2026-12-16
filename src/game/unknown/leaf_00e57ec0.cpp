/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_member00e57ec0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bd958.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_shared.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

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
