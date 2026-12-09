/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16a9168 (tlg_game_command003e4440.h): it stores the vtable and releases
 * the block of the points at +0x18 (tlg_game_array.h). The destructor is the
 * class's key function, so this file emits the vtable; the deleting one is
 * the compiler's. */
Object0134f4d0::~Object0134f4d0() {}

/* derived name: slot 3 (FUN_003e3e60), the drawing slot of the commands
 * (tlg_game_command003e4440.h; most are a bare return in this build): up to
 * 32 of the points copied to a local. Nothing reads the copy here; what the
 * base keeps is the count's test, the clamp and the copy loop's own test
 * (`test eax, eax; jle; cmp eax, 0x21; mov ecx, 0x20; cmovl ecx, eax; test
 * ecx, ecx; ret`). */
void Object0134f4d0::slot3()
{
    int count = points.size();
    if (count > 0) {
        Float4A buffer[32];
        int copied = count < 32 ? count : 32;
        for (int i = 0; i < copied; i++) {
            buffer[i] = points[i];
        }
    }
}
