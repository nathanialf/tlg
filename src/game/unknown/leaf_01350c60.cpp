/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_eventhandlerext.h"

void EventHandlerExt::FUN_01350c60(const Ref00503fb0<ActionHandler> &handler)
{
    actionHandlers.lock.lock();
    actionHandlers.pushOwned(handler);
    flags |= 2;
    actionHandlers.lock.unlock();
}
