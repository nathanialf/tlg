/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object013cfb60.h"

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived names: what the function reads of its first argument, whose class is not traced */
struct Model00fbc870 { /* derived name */
    u8 unknown0[0x2a0];
    Object013cfb60 *unknown2a0; /* +0x2a0 */
};

/* NONMATCHING: 351 vs 316 bytes (d1113), as an external function: its caller is not written
 * derived names: the time a held hang target has been out is raised by a step; once it reaches aliveTime the
 * reference is emptied through the object's setter. Called eight times by FUN_00f96d50 alone, not written. */
void FUN_00fbc870(Model00fbc870 *model,
                  void (Object013cfb60::*set)(AtomicRef0045c470<Object016b9108>),
                  AtomicRef0045c470<Object016b9108> *(Object013cfb60::*get)(),
                  float step) /* derived name */
{
    Object016b9108 *current = (model->unknown2a0->*get)()->get();
    if (!current || !isA(current, D_58222f8))
        return;
    HomingHandTarget *target = static_cast<HomingHandTarget *>(current);
    target->unknown74 += step;
    if (target->unknown74 >= target->aliveTime)
        (model->unknown2a0->*set)(AtomicRef0045c470<Object016b9108>());
}
