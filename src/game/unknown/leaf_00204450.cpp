/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debuggeometries057c9c60.h"
#include "tlg_game_object013d35e0.h"

/* slot 7 */
void Object016a76f8::FUN_001af750()
{
    D_57c9c60->lock.lock();
    D_57c9c60->addOnce(AtomicRef0045c470<Object016a76f8>(this));
    D_57c9c60->lock.unlock();
}

/* slot 8 */
void Object016a76f8::slot8()
{
    D_57c9c60->lock.lock();
    const int index = D_57c9c60->indexOf(AtomicRef0045c470<Object016a76f8>(this));
    if (index >= 0)
        D_57c9c60->removeSwap(index);
    D_57c9c60->lock.unlock();
}
