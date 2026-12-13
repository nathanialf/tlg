/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

Object016abe10::~Object016abe10()
{
    if (D_57c9390 && D_57c9390->cameras()) {
        Cameras00617af0 *cameras = D_57c9390->cameras();
        int index = -1;
        for (unsigned i = 0; i < cameras->cameras.size(); ++i) {
            if (cameras->cameras[i] == this) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            Object016abe10 *&slot = cameras->slots[kind];
            if (cameras->current == slot)
                cameras->current = 0;
            slot = 0;
            cameras->cameras.removeAt(index);
        }
    }
}
