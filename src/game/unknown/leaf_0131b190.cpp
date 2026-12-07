/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: slot 18: slot 19 (Map, FUN_0131a010) called with its
 * arguments and 0 inserted as the size; the result is an int a caller tests
 * for a failure (FUN_00df3550: `test eax, eax; js`). Map is called by its
 * address name until it is matched (a direct call: the class is final). */
int FUN_0131a010(JsDeviceContext *self, Object016c3be0 *resource, u32 subresource, u32 mapType,
                 u32 mapFlags, u32 size, JsMappedSubresource *mapped); /* derived name */

int JsDeviceContext::slot18(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags,
                            JsMappedSubresource *mapped)
{
    return FUN_0131a010(this, resource, subresource, mapType, mapFlags, 0, mapped);
}
