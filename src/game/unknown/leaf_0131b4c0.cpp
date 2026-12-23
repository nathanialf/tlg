/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived name: the first counter's address written, then the register 1
 * set to 0x11000102 */
void JsDeviceContext::BeginOcclusion(void *block)
{
    context.commands.writeCounterAddress(static_cast<const u64 *>(block), 0);
    context.commands.setRegister1(0x11000102);
}
