/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134a810.h"

/* FUN_0134b4e0: the constructor of the class whose vtable is at 0x16c7328
 * (tlg_game_object0134a810.h) */
Object0134a810::Object0134a810(const Float4A &first, const Float4A &second, void *pointer)
    : Request00912740(1), unknown10(first), unknown20(second), unknown30(pointer), unknown38(0),
      unknown3c(0), unknown40(1), unknown44(0), hit(0.0f, 0.0f, 0.0f, 0.0f), unknown60(0),
      unknown80(0)
{
    vectors.clear(8);
}
