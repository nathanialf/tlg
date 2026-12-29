/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135e680.h"

/* derived name: FUN_0135e680, the base-object destructor (D2) of
 * Object016cb318: the body is empty; the members go, the last first.
 * FUN_0135f620, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
template <> Object016cb318::~Detector0135e680() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0135f4d0(Object016cb318 *self) /* derived name */
{
    self->Object016cb318::~Object016cb318();
}

/* derived name (tlg_game_object0135e680.h) */
template <> const Result0134af20 &Object016cb318::result() const
{
    if (!unknown1c4)
        return state10.part10.result30;
    return statea0.path10.entries30.at(pick1d4.index);
}

template <> Result0134af20 &Object016cb318::result()
{
    return unknown1c4 ? statea0.path10.entries30.at(pick1d4.index) : state10.part10.result30;
}
