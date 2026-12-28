/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object013cfb60.h"
#include "tlg_game_fademodel00f844f0.h"

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* NONMATCHING: 337 vs 335 bytes (d1113), as an external function: its caller is not written
 * derived names: one of the held object's references replaced through its setter, unless the one it holds now is not a hang
 * target or is one whose allowPAOverwrite is zero: FUN_01214c00's text. Called by FUN_00f75a60 alone, not written. */
void FUN_00f852b0(FadeModel00f844f0 *model,
                  void (Object013cfb60::*set)(AtomicRef0045c470<Object016b9108>),
                  AtomicRef0045c470<Object016b9108> *(Object013cfb60::*get)(),
                  const AtomicRef0045c470<Object016b9108> &reference) /* derived name */
{
    Object016b9108 *current = (model->variable->*get)()->get();
    if (current && (!isA(current, D_58222f8) ||
                    static_cast<HomingHandTarget *>(current)->allowPAOverwrite == 0))
        return;
    (model->variable->*set)(reference);
}
