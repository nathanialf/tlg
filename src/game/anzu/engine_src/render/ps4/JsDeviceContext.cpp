/* src/game/anzu/engine_src/render/ps4/JsDeviceContext.cpp: the render's
 * device context (D:/trico/engine/anzu/engine_src/render/ps4/JsDeviceContext.cpp,
 * the file its checks name; config/homes.base.txt). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_gnm.h"
#include "tlg_libc.h"

/* The file as its checks name it (0x15ccaa1). */
#define JS_DEVICE_CONTEXT_CPP /* derived name */                                                   \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDeviceContext.cpp"

/* derived names: a check of this file, reported through FUN_012fbca0 as the
 * library's are (tlg_game_gnm.h) */
#define JS_ASSERT_MSG(line, condition, ...)                                                        \
    GNM_ASSERT_MSG(JS_DEVICE_CONTEXT_CPP, line, condition, __VA_ARGS__)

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

/* derived name: the target's tiles cleared to a tile word (JsDeviceContext.cpp:272
 * checks the target's tile address) */
void FUN_0131d690(CommandBuffer01496a80 *buffer, const DepthRenderTarget01499280 *target,
                  Htile0131d690 htile);

/* derived name: the target's tiles cleared to one depth (from FUN_01310920
 * at 0x1311178 and 0x1311362): bit 29 of the stencil word disables the
 * stencil's tiles (JsDeviceContext.cpp:287 to 298) */
// NONMATCHING: 75/87, same size: in the second report of each arm the base reloads the spilled double
// (`vmovsd xmm0, [rbp-0x30]`) first, before the format's lea and the other arguments; this build reloads it last.
void FUN_0131cc50(CommandBuffer01496a80 *buffer, const DepthRenderTarget01499280 *target,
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
    FUN_0131d690(buffer, target, htile);
}
