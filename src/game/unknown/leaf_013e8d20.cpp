/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_base016b4560.h"
#include "tlg_game_foot013e8d20.h"

/* derived names: the joint's position taken, the foot's velocity the move
 * from the last position times the scale (the w lane the position's own),
 * the position kept; on a contact the name "FootContact" posted with the
 * skeleton owner's name and the foot's (FUN_00fe1b70); called by FUN_00fdf160 for two feet, the twin of FUN_0147f100 in another unit */
// The base keeps the name's index in r14d across FUN_00fe1b70 and the release's `lock xadd`
// by the memory dependence rule (tools/patches/llvm-3.7.1-atomic-01-ordered-rmw-uncaptured-local.patch).
void FUN_013e8d20(Foot013e8d20<FadeModel013e8d20> *foot, int first, int contact,
                  float scale) /* derived name */
{
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    foot->model->FUN_013ce2d0(&position, foot->joint, foot->model->poses);
    if (first)
        foot->previous = position;
    Float4A velocity = position;
    velocity.x = (position.x - foot->previous.x) * scale;
    velocity.y = (position.y - foot->previous.y) * scale;
    velocity.z = (position.z - foot->previous.z) * scale;
    foot->model->work->values1e30.footContactVelo.at(foot->slot) = velocity;
    foot->previous = position;
    if (contact) {
        FadeModelBase013d4610 *model = foot->model;
        FUN_00fe1b70(Name("FootContact"), model->context18->node->name, foot->name);
    }
}
