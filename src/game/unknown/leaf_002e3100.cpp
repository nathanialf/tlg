/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object002e3680.h"

/* derived name: the move put back: no longer active, its eight references
 * cleared, the first list's references released and its count cleared (the
 * block kept), the direction and the start time set back, then the rest by
 * FUN_002e3680 (0x2e367b, a tail call) */
void FUN_002e3100(Object002e3680 *move) /* derived name */
{
    move->active = 0;
    move->held28.clear();
    move->held30.clear();
    move->held38.clear();
    move->held40.clear();
    move->held48.clear();
    move->held50.clear();
    move->held58.clear();
    move->held60.clear();
    move->list68.removeAll();
    move->direction = 0;
    move->autoStartTime = 0.0f;
    FUN_002e3680(move);
}
