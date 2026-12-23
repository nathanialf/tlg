/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134b370.h"

/* FUN_0134b600: the constructor of the class whose vtable is at 0x16c7438
 * (tlg_game_object0134b370.h) from two points and a pointer */
Object0134b370::Object0134b370(const Float4Data &first, const Float4Data &second, void *pointer)
    : Request00912740(4), unknown10(first), unknown20(second), unknown30(pointer), unknown38(0),
      unknown40(0), unknown44(1), unknown50(5, 5, 5, 1), unknown60(5, 5, 5, 1), unknown70(0.0f),
      unknown74(0), unknown78(0), unknowna0(0), unknownf0(0), unknownf4(0), unknownf8(0),
      unknown100(0), unknown108(0), unknown10c(-1), unknown110(0)
{
    vectors.clear(32);
}
