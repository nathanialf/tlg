/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba730.h"

/* derived name: the constructor FUN_00d4d3b0: the base built with the name,
 * the members empty, then the body: the base's +0x34 made 1 and bit 17 of
 * its flags set, the matrix made the identity, the rest cleared and the two
 * exchanged references emptied. */
Object016ba730::Object016ba730(const Name &name)
    : Object016ba190(name), unknown180(0), unknown188(0x80000000), unknown190(1), unknown194(),
      unknown1f0(0)
{
    unknown34 = 1;
    renderableFlags |= 0x20000;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            matrix110[i][j] = i == j ? 1.0f : 0.0f;
    unknown184 = -1;
    unknown150.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown1c0[0].set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown1c0[1].set(0.0f, 0.0f, 0.0f, 0.0f);
    index160 = -1;
    memset(unknown220, 0, sizeof(unknown220));
    unknown1b0.set(0.0f, 0.0f, 0.0f, 0.0f);
    held1e0[0].clear();
    held1e0[1].clear();
}
