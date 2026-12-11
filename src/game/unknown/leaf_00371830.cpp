/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_condorai2slidecontroller.h"
#include "tlg_math.h"

/* FUN_00371830: the entry appended, the block grown through the owner its
 * header names (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa`
 * at 0x3718c5) */
void CondorAi2SlideController::add(const Float4A &from, const Float4A &to, int index, float value)
{
    entries.pushOwned(Entry00371830(from, to, index, value));
}
