/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscomputecontext.h"

/* derived names: FUN_01302220 called with the context, the buffer and the
 * view (64-bit, `mov rdx, rcx`), the offset unused, as a tail call. */
void JsComputeContext::CopyStructureCount(JsBuffer *pDstBuffer, u32,
                                          JsUnorderedAccessView *pSrcView)
{
    FUN_01302220(pDstBuffer, pSrcView);
}
