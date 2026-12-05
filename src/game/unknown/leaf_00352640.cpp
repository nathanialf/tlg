/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a88c8.h"

/* derived name: each block of records there destroyed (its records'
 * references released, the last record first, the count in the 16-byte
 * cookie before them: `mov rax, [r12-8]`) and freed, and its pointer
 * cleared */
void Object016a88c8::releaseEntries()
{
    if (entries68) {
        delete[] entries68;
        entries68 = 0;
    }
    if (entries70) {
        delete[] entries70;
        entries70 = 0;
    }
}
