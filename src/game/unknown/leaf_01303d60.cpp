/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_jscomputecontext.h"

/* BeginOcclusion (the report's name for the function): ASSERT(0), nothing
 * else. */
void JsComputeContext::BeginOcclusion(void *)
{
    ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 754, 0);
}
