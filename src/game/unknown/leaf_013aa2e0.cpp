/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node013aa2e0.h"

Node013aa2e0::~Node013aa2e0()
{
    for (unsigned i = 0; i < children.size(); ++i)
        delete children.at(i);
}
