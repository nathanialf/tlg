/* src/game/anzu/engine_src/render/ps4/JsDeviceContext.cpp: the render's
 * device context (D:/trico/engine/anzu/engine_src/render/ps4/JsDeviceContext.cpp,
 * the file its checks name; config/homes.base.txt). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_drawcontext.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_member01313f00.h"
#include "tlg_game_object05adaaa8.h"
#include "tlg_libc.h"

/* The file as its checks name it (0x15ccaa1). */
#define JS_DEVICE_CONTEXT_CPP /* derived name */                                                   \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDeviceContext.cpp"

/* derived names: a check of this file, reported through FUN_012fbca0 as the
 * library's are (tlg_game_gnm.h) */
#define JS_ASSERT_MSG(line, condition, ...)                                                        \
    GNM_ASSERT_MSG(JS_DEVICE_CONTEXT_CPP, line, condition, __VA_ARGS__)

/* derived name: a check of this file reported with the text of its
 * expression, the library's way ("Assertion '%s' failed.", 0x15cd86f) */
#define JS_ASSERT(line, condition, text)                                                           \
    JS_ASSERT_MSG(line, condition, "Assertion '%s' failed.", text)

/* derived names: a shader object of the render as far as the clear reads
 * it: the library's shader at +0x120 */
struct JsShader0131c920 {
    u8 unknown0[0x120];
    const PsShader0132bad0 *nativeShader; /* +0x120 */
};

/* the pixel shader the clear draws with: g_pClearPs, as the check at
 * JsDeviceContext.cpp:207 names it */
extern JsShader0131c920 *D_5ada928;

inline const PsShader0132bad0 *JsDevice::GetNativeShader(const JsShader0131c920 *shader)
{
    return shader->nativeShader;
}

/* leaf_012fb9c0.cpp */
void FUN_012fb9c0(CommandBuffer01496a80 *buffer, const DepthRenderTarget01499280 *target);
/* derived name: the viewport from the corner and the extent given, with
 * the depth's scale and offset (not written) */
void FUN_0132f5c0(DrawCommands01330140 *context, u32 left, u32 top, u32 width, u32 height,
                  float zScale, float zOffset);

/* derived names: a depth target's hierarchical tile word: the depth range in
 * 14-bit steps (bits 4 to 17 and 18 to 31) when the target's stencil tiles
 * are disabled, else the depth in bits 18 to 31 beside the stencil's bits */
union Htile0131d690 { /* derived name */

    struct {
        u32 zMask : 4;
        u32 minZ : 14;
        u32 maxZ : 14;
    } hiZ;

    struct {
        u32 zMask : 4;
        u32 stencil : 14; /* not traced */
        u32 maxZ : 14;
    } hiZhiS;

    u32 asInt;
};

/* the largest depth the tile word holds (16383, at 0x14e2ecc) */
static const float kMaximumZValue = 16383.0f; /* derived name */

/* derived name: memory filled by a compute shader with a pattern of the words
 * given, repeated (not written) */
void FUN_0131c450(DrawCommands01330140 *context, u32 *address, u32 dwords, const u32 *pattern,
                  u64 patternDwords);

/* derived name: the bytes one slice of a depth target's tiles takes
 * (leaf_0149a140.cpp) */
u32 htileSliceSize(const DepthRenderTarget01499280 *target);

/* ClearHtileSurface (the name its report gives, 0x15cd5a4; FUN_0131d690):
 * the target's tiles cleared to a tile word: the event 0x2c, the word put in
 * the command buffer and copied over the slices of the view by a compute
 * shader, then the wait for it */
void ClearHtileSurface(DrawCommands01330140 *context, const DepthRenderTarget01499280 *target,
                       Htile0131d690 htile)
{
    JS_ASSERT_MSG(272, target->word24, "depthTarget (0x%p) has no HTILE surface.", target);
    CommandBuffer01496a80 &commands = context->commands;
    if (commands.remaining() >= 2 || commands.reserve(&commands, 2, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0004600;
        packet[1] = 0x72c;
        commands.cursor += 2;
    }
    u32 *tiles = reinterpret_cast<u32 *>(static_cast<u64>(target->word24) << 8);
    const u32 firstSlice = target->sliceView & 0x7ff;
    const u32 slices = (target->sliceView >> 13 & 0x7ff) - firstSlice + 1;
    u32 *address = tiles + firstSlice * htileSliceSize(target) * slices / 4;
    const u32 dwords = htileSliceSize(target) * slices / 4;
    u32 *pattern = static_cast<u32 *>(commands.allocateFromCommandBuffer(sizeof(u32), 2));
    *pattern = htile.asInt;
    FUN_0131c450(context, address, dwords, pattern, 1);
    COMMAND_BUFFER_WAIT_FOR_COMPUTE(commands, 0xc40000);
}

/* ClearHtileSurface (the reports' name for the function, 0x15cd5a4;
 * FUN_0131cc50): the target's tiles cleared to one depth (from FUN_01310920
 * at 0x1311178 and 0x1311362): bit 29 of the stencil word disables the
 * stencil's tiles (JsDeviceContext.cpp:287 to 298) */
void ClearHtileSurface(DrawCommands01330140 *context, const DepthRenderTarget01499280 *target,
                       float depth)
{
    Htile0131d690 htile;
    htile.asInt = 0;
    if (target->word4 & (1u << 29)) {
        JS_ASSERT_MSG(287, depth >= 0.0f && depth <= 1.0f,
                      "minZ value of %f is not between 0 and 1", depth);
        JS_ASSERT_MSG(288, depth >= 0.0f && depth <= 1.0f,
                      "maxZ value of %f is not between 0 and 1", depth);
        htile.hiZ.zMask = 0;
        htile.hiZ.minZ = static_cast<u32>(floorf(depth * kMaximumZValue));
        htile.hiZ.maxZ = static_cast<u32>(ceilf(depth * kMaximumZValue));
    } else {
        JS_ASSERT_MSG(297, depth >= 0.0f && depth <= 1.0f,
                      "minZ value of %f is not between 0 and 1", depth);
        JS_ASSERT_MSG(298, depth >= 0.0f && depth <= 1.0f,
                      "maxZ value of %f is not between 0 and 1", depth);
        htile.hiZhiS.zMask = 0;
        htile.hiZhiS.maxZ = static_cast<u32>(floorf(depth * kMaximumZValue));
    }
    ClearHtileSurface(context, target, htile);
}

/* the depth target cleared by a draw: the colour targets masked off, the
 * target set, the clear's pixel shader set with a constant buffer of 16
 * zero bytes in the command buffer (the pixel stage's slot 0), the
 * viewport the target's size (its word at +0x30, the width in the low
 * half), the draw of three indices; then the colour mask and the render
 * control register restored */
void ClearDepthStencil(DrawCommands01330140 *context, const DepthRenderTarget01499280 *target)
{
    JS_ASSERT(207, JsDevice::GetNativeShader(D_5ada928), "JsDevice::GetNativeShader( g_pClearPs )");
    context->commands.setContextRegister(0x8e, 0);
    FUN_012fb9c0(&context->commands, target);
    Member01313f00 &member = context->member;
    setShader0132bad0(&member, JsDevice::GetNativeShader(D_5ada928), &member.stages[1]);
    void *constants = context->commands.allocateFromCommandBuffer(16, 2);
    memset(constants, 0, 16);
    Buffer0132acd0 buffer;
    buffer.initAsConstantBuffer(constants, 16);
    buffer.setMemoryTypeReadOnly();
    FUN_0132acd0(&member, 1, 0, buffer.regs);
    FUN_0132f5c0(context, 0, 0, target->word30 & 0xffff, target->word30 >> 16, 0.5f, 0.5f);
    FUN_0132e330(&member);
    FUN_01330140(context);
    context->writeOwedMarker();
    member.unknowne554 = 0;
    context->commands.setContextRegister(0x8e, 0xf);
    context->commands.setContextRegister(0, 0);
}

namespace sce
{
namespace Gnm
{
/* the name the constructor's check spells (0x15cca43), the value it
 * compares with */
static const u32 kGdsMaxAddressForDispatchDrawKickRingBufferCounters = 0xffc;
} // namespace Gnm
} // namespace sce

/* FUN_0130c660: the rings' block and the two command buffers' taken from the
 * device, the graphics library's context set up over them, a block for the
 * member's words and one for the context's second buffer, the counters'
 * places in the global data share (more of it in the Neo mode); then the
 * state set back to its start */
// NONMATCHING: 2703 of 2566 bytes in the game's prefix. EQUAL (437 of 437) in a mini with three
// things it waits for: the library's file built without optimisation, its functions that have no
// address made local at the link, and D_5adaaa8 held local there (kept in rdi over the stores at
// 0x130c708 to 0x130c757).
JsDeviceContext::JsDeviceContext()
    : JsDeviceContextBase(2), unknown4690(nullptr), unknown4698(nullptr), unknown47ac(0),
      unknown13060(0), unknown13088(0)
{
    unknown46a8 = 0x1ff;
    unknown46ac[0] = 0x1fd;
    unknown46ac[1] = 0x1ff;
    unknown46ac[2] = 0x1fd;
    unknown46ac[3] = 0;
    unknown46ac[4] = 0x1fd;
    unknown46ac[5] = 0x1c;
    changed46a4 = false;
    entry130a0 = D_5adaaa8->AllocateGarlicMemory(0x26f000, 4, 4);
    entry130a8 = D_5adaaa8->AllocateOnionMemory(0x800000, 4, 4);
    entry130b0 = D_5adaaa8->AllocateOnionMemory(0x400000, 4, 4);
    unknown4438 = 0;
    context.init(entry130a8, 0x800000, entry130b0, 0x400000, entry130a0, 64);
    entry47b8 = D_5adaaa8->AllocateGarlicMemory(0xc0, 4, 4);
    context.member.unknowne488 = reinterpret_cast<u64>(entry47b8);
    entry13098 = nullptr;
    entry13090 = D_5adaaa8->AllocateOnionMemory(0x3ffffc, 4, 4);
    context.setConstantCommands(entry13090, 0x3ffffc);
    context.unknownc0 = static_cast<u8 *>(static_cast<void *>(D_5adaaa8->unknown30250[2])) + 0x30;
    memset(viewports, 0, sizeof(viewports));
    unknown130bc = 0x40;
    unknown130c0 = 0;
    const u32 counterBytes = FUN_012fcfd0() == 1 ? 0x330 : 0x320;
    m_gdsTopOffsetForDispatchDraw = D_5adaaa8->AllocateGdsMemory(counterBytes, 16);
    ANZU_ASSERT(JS_DEVICE_CONTEXT_CPP, 685,
                m_gdsTopOffsetForDispatchDraw <
                    sce::Gnm::kGdsMaxAddressForDispatchDrawKickRingBufferCounters);
    counterBase = D_5adaaa8->AllocateGdsMemory(0x40, 4);
    FUN_0130d070();
}
