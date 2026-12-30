/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_track013e8390.h"

/* derived name: slot 0 of the vtable at 0x16d7b80 (built by FUN_0129ea30),
 * as leaf_0148c5d0.cpp's: slot 0 of the track classes (FUN_013e8390, the
 * model and the control passed on in rsi and rdx), then the index of the
 * model's joint "jt_RotAxis" kept at +0x18 in place of the one found there
 * (the model viewed as this file's owner: tlg_game_joints0148a5e0.h) */
void FUN_0148a5e0(Track013e8390 *self, FadeModelBase013d4610 *model,
                  FadeControl013e7030 *control) /* derived name */
{
    FUN_013e8390(self, model, control);
    self->joint = reinterpret_cast<const Owner0148a5e0 *>(self->model)
                      ->skeleton.jointIndex(Name("jt_RotAxis"));
}
