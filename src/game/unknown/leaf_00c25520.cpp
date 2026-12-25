/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugprinter059386f8.h"

/* derived name: the fields before the arrays made in declaration order, the
 * arrays, then the body: the words at the start and at +0x228 cleared, the
 * scales, the index and the singleton's pointer set */
/* equal in a module with leaf_0139e0d0.cpp (currentHeapIndex() in line) */
Object059386f8::Object059386f8()
{
    reset();
    memset(&characters, 0, sizeof(characters));
    scale170 = 1.0f;
    scale174 = 1.0f;
    unknown38 = 0;
    unknown178 = 0;
    index = -1;
    ratio = 0;
    D_59386f8 = this;
}

/* derived name: every list emptied but the one at +0x1e0 (0xc25f4d to
 * 0xc2604b: the texts' textures dropped, the other elements have nothing to
 * drop), the blocks kept, the characters back to the one that is always
 * there, then the first clip made again (0xc26056) */
void Object059386f8::clear()
{
    lock.lock();
    characters.used = 1;
    texts.removeAll();
    arrays[0].removeAll();
    arrays[1].removeAll();
    arrays[2].removeAll();
    lines.removeAll();
    clips.removeAll();
    clips.add();
    lock.unlock();
}
