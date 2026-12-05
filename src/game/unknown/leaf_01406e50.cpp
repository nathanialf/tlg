/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rows01406e50.h"

/* FUN_0140b710: no count yet, one value in each array */
Rows01406e50::Rows01406e50() : count(0)
{
    first.resize(1);
    second.resize(1);
}

/* FUN_01406e50, FUN_01406f80, FUN_014072a0 and FUN_014070d0 */
template void Rows01406e50::set<3>(const float (&rows)[2][3]);
template void Rows01406e50::set<4>(const float (&rows)[2][4]);
template void Rows01406e50::set<9>(const float (&rows)[2][9]);
template void Rows01406e50::set<10>(const float (&rows)[2][10]);
