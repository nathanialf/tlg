/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose0102fae0.h"

/* derived names: FUN_0102fae0's body (leaf_0102fae0.cpp) in FUN_01277e50's
 * file: the joints' rotations of a pose made relative: each of the last
 * three the turn from the joint before it, the first the turn from the
 * owner's node */
void FUN_012801d0(Object0102fae0 *self, Array05943280<Joint0102fae0> *relative,
                  int index) /* derived name */
{
    for (int k = 3; k > 0; --k) {
        relative->at(k).rotation = product(conjugate(self->poses[index].at(k - 1).rotation),
                                           self->poses[index].at(k).rotation);
    }
    relative->at(0).rotation =
        product(conjugate(self->root->rotation), self->poses[index].at(0).rotation);
}
