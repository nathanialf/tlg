/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object01476130.h"

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived names: what the function reads of its first argument, whose class is not traced */
struct Model0124aea0 { /* derived name */
    u8 unknown0[0x280];
    Object01476130 *unknown280; /* +0x280 */
};

/* NONMATCHING: 351 vs 316 bytes (d1113), as an external function: its caller is not written
 * derived names: the time a held hang target has been out is raised by a step; once it reaches aliveTime the
 * reference is emptied through the object's setter. Called eight times by FUN_01228180 alone, not written. */
void FUN_0124aea0(Model0124aea0 *model,
                  void (Object01476130::*set)(AtomicRef0045c470<Object016b9108>),
                  AtomicRef0045c470<Object016b9108> *(Object01476130::*get)(),
                  float step) /* derived name */
{
    Object016b9108 *current = (model->unknown280->*get)()->get();
    if (!current || !isA(current, D_58222f8))
        return;
    HomingHandTarget *target = static_cast<HomingHandTarget *>(current);
    target->unknown74 += step;
    if (target->unknown74 >= target->aliveTime)
        (model->unknown280->*set)(AtomicRef0045c470<Object016b9108>());
}
