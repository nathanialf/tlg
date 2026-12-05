/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1f68.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * it is left in the executable): its creator FUN_00cf9470 calls it at the unit
 * stage and the link inlines it (round 737E: with the arrays' owner index a
 * call, the constructor is one block and would take the unit stage's
 * single-block inline bonus in the creator's unit). With it the class's
 * vtable and its implicit destructors, FUN_013b34f0 and FUN_013b35a0, are
 * emitted here. */
Object016d1f68::Object016d1f68(const Name &name) : Object016b9ba0(name, 7) {}
