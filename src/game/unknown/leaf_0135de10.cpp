/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb240.h"

/* FUN_0135de10: the constructor of the class whose vtable is at 0x16cb240
 * (tlg_game_object016cb240.h) */
// NONMATCHING: 9/133, 693 bytes against 692: the stores before the lists. Here MemCpyOpt makes
// the four -1 ints one memset (two 64-bit stores) and the zeros at +0x10 and +0x14 merge into one
// 64-bit store; the base stores the four as one vector (vpcmpeqd) and each zero alone, in the order
// +0x8, +0x34, +0x3c, +0x10, +0x14, +0x18, +0x28, +0x30, +0x2c, +0x38 (a merged or split stores
// residual; the lists after them, from +0x60, are the members' constructors).
Object016cb240::Object016cb240()
    : unknown8(0), unknown10(0), unknown14(0), unknown18(-1), unknown1c(-1), unknown20(-1),
      unknown24(-1), unknown28(0), unknown2c(5.0f), unknown30(0), unknown34(0), unknown38(0),
      unknown3c(0.2f)
{
    unknown8 = 1.0f;
}
