/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugprinter059386f8.h"

/* derived name: the fields before the arrays made in declaration order, the
 * arrays, then the body: the words at the start and at +0x228 cleared, the
 * scales, the index and the singleton's pointer set */
/* equal in a module with leaf_0139e0d0.cpp (currentHeapIndex() in line) */
Object059386f8::Object059386f8()
{
    reset();
    for (int i = 0; i < 5; ++i)
        unknown228[i] = 0;
    scale170 = 1.0f;
    scale174 = 1.0f;
    unknown38 = 0;
    unknown178 = 0;
    index = -1;
    ratio = 0;
    D_59386f8 = this;
}
