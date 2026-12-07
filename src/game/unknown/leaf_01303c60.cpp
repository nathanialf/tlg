/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object01499f30.h"

/* slot 4: the query's slot 3 called with the context, null skipped, as a
 * tail call. */
void JsComputeContext::Begin(Object01499f30 *pAsync)
{
    if (pAsync) {
        pAsync->Begin(this);
    }
}
