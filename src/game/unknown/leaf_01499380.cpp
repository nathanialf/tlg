/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_libc.h"

/* the compute stage's bindings set by the inline SetConstantBuffers for a stage
 * (tlg_game_jsdevicecontext.h; its checks' __FUNCTION__ names it), inlined
 * here */
void JsDeviceContext::CSSetConstantBuffers(u32 StartSlot, u32 NumBuffers,
                                           JsBuffer *const *ppConstantBuffers)
{
    SetConstantBuffers(JS_SHADER_STAGE_CS, StartSlot, NumBuffers, ppConstantBuffers);
}
