/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object01499f30.h"

/* slot 13: -2 without a query, else what the query's slot 5 returns for
 * the context and the three further arguments, passed on, as a tail call. */
int JsComputeContext::GetData(Object01499f30 *pAsync, void *pData, u32 DataSize, u32 GetDataFlags)
{
    if (pAsync) {
        return pAsync->FUN_0131f300(this, pData, DataSize, GetDataFlags);
    }
    return -2;
}
