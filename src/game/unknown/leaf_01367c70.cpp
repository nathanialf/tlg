/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_animassoctransitcontext.h"

/* derived name: `target` taken over `duration` (called from FUN_00719c40 and
 * FUN_00b02470): a new target moves the current one to m_PrevData and
 * restarts the time; the same one only adds the duration */
void FUN_01367c70(AnimAssocTransitContext *context, Object016b9108 *target, float duration)
{
    context->m_Changed = 0;
    if (context->m_CurrentData.get() != target) {
        context->m_PrevData.set(context->m_CurrentData.get());
        context->m_CurrentData.set(target);
        context->m_Changed = 1;
        context->m_ElapsedTime = 0;
    }
    context->m_ElapsedTime += duration;
}
