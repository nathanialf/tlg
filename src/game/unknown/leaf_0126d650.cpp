/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object01476130.h"

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived names: what the function reads of its first argument, whose class is not traced */
struct Model0126d650 { /* derived name */
    u8 unknown0[0x270];
    Object01476130 *unknown270; /* +0x270 */
};

/* NONMATCHING: 337 vs 335 bytes (d1113), as an external function: its caller is not written
 * derived names: one of the held object's references replaced through its setter, unless the one it holds now is not a hang
 * target or is one whose allowPAOverwrite is zero: FUN_01214c00's text. Called by FUN_0124f080 alone, not written. */
void FUN_0126d650(Model0126d650 *model,
                  void (Object01476130::*set)(AtomicRef0045c470<Object016b9108>),
                  AtomicRef0045c470<Object016b9108> *(Object01476130::*get)(),
                  const AtomicRef0045c470<Object016b9108> &reference) /* derived name */
{
    Object016b9108 *current = (model->unknown270->*get)()->get();
    if (current && (!isA(current, D_58222f8) ||
                    static_cast<HomingHandTarget *>(current)->allowPAOverwrite == 0))
        return;
    (model->unknown270->*set)(reference);
}
