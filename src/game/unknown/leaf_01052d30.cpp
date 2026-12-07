/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01052d30.h"

/* derived name: the complete destructor: the record at +0x400 deleted, then
 * the members released last first (tlg_game_object01052d30.h) */
Object01052d30::~Object01052d30()
{
    delete record400;
}
