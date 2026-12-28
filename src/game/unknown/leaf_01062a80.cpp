/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object013cfb60.h"

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived names: what the function reads of its first argument, whose class is not traced */
struct Model01062a80 { /* derived name */
    u8 unknown0[0x248];
    Object013cfb60 *unknown248; /* +0x248 */
};

/* NONMATCHING: 337 vs 335 bytes (d1113), as an external function: its caller is not written
 * derived names: one of the held object's references replaced through its setter, unless the one it holds now is not a hang
 * target or is one whose allowPAOverwrite is zero: FUN_01214c00's text. Called by FUN_0104c900 alone, not written. */
void FUN_01062a80(Model01062a80 *model,
                  void (Object013cfb60::*set)(AtomicRef0045c470<Object016b9108>),
                  AtomicRef0045c470<Object016b9108> *(Object013cfb60::*get)(),
                  const AtomicRef0045c470<Object016b9108> &reference) /* derived name */
{
    Object016b9108 *current = (model->unknown248->*get)()->get();
    if (current && (!isA(current, D_58222f8) ||
                    static_cast<HomingHandTarget *>(current)->allowPAOverwrite == 0))
        return;
    (model->unknown248->*set)(reference);
}
