/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_track013e8390.h"

/* derived names: slot 0: the model and the control kept, the index of the
 * model's joint "jt_PaAxis" found, and that joint's position and rotation
 * read. The overriders (leaf_0148a5e0.cpp, leaf_0148c5d0.cpp,
 * leaf_01406e10.cpp) call it first, the model and the control still in
 * their registers. The skeleton at +0x40 of the model is the one
 * tlg_game_joints0148a5e0.h names Skeleton0148a5e0 (its lookup by name). */
void FUN_013e8390(Track013e8390 *self, FadeModelBase013d4610 *model,
                  FadeControl013e7030 *control) /* derived name */
{
    self->model = model;
    self->control = control;
    self->joint = model->jointIndex(Name("jt_PaAxis"));
    Object013cd320 &skeleton = *self->model;
    const int joint = self->joint;
    skeleton.FUN_013ce2d0(&self->position, joint, skeleton.poses);
    skeleton.FUN_013ce660(&self->rotation, joint, skeleton.poses);
}
