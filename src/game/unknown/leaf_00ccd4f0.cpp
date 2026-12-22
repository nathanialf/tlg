/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"
#include "tlg_game_object01388080.h"

inline void Constraint::removeLocked(Object016b85e0 *node, ConstraintTargetExt *target)
{
    D_5938c40->world->lockWrite();
    node->removeChild(target);
    D_5938c40->world->unlockWrite();
}

inline void Constraint::detach(const AtomicRef0045c470<ConstraintTargetExt> &target)
{
    if (target.get()->node != 0) {
        target.get()->constraint = 0;
        removeLocked(target.get()->node, target.get());
    }
}

Constraint::~Constraint()
{
    detach(targets[0]);
    detach(targets[1]);
}
