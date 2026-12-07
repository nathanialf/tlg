/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived name: stores its pointer argument at +0x4670, the compute shader
 * PrepareDispatch reads (m_pCurrentComputeShader); the other two arguments
 * are not read. */
void JsDeviceContext::setComputeShader(JsComputeShader *value, void *const *, u32)
{
    m_pCurrentComputeShader = value;
}
