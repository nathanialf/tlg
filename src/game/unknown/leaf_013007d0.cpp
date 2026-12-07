/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"

/* derived name: stores its pointer argument at +0x1d10. The pointer's target
 * is not traced; the other two arguments are not read. */
void JsComputeContext::setComputeShader(JsComputeShader *value, void *const *, u32)
{
    unknown1d10 = value;
}
