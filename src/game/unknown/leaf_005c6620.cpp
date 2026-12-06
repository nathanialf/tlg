/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb260.h"

/* the thirteen name tables at 0x17aa930 and the parameter table at 0x17aaa00
 * (FUN_01358c30 binds its names), and the count of live objects */
extern NameTable016cb108 D_17aa930[13];
extern Parameter01358c30 D_17aaa00[82];
extern int D_5809460;

/* FUN_005c6060: the bases made (the second in line), the own members
 * empty, then the tables handed to the first base (the first object binds
 * their names) */
// NONMATCHING: module probe (with leaf_01358c30, leaf_0139e0d0) 1345 bytes against 1471: every
// Entry0135de10 store run differs (the build makes memsets of the -1 ids and of the zero words
// +0x18..+0x2c, the base keeps each word its own dword store and the ids one vector), and
// attachParameters' table loop walks by index where the base advances a pointer
Object016abc58::Object016abc58(const Name &name)
    : Object016cb108(name), unknown15e0(), entry15f0(5, 0.2f), unknown1630(0), unknown1650(0),
      entry16b0(0, 0), entry16e8(0, 0), unknown1720(), unknown1740(0), unknown1750(),
      unknown1780(3), unknown17d0(), unknown187c(), unknown18a0()
{
    attachParameters(2, D_17aa930, 13, D_17aaa00, 82, &D_5809460);
}

/* FUN_005c6620, the complete destructor (tlg_game_object016cb260.h): the
 * body is empty; the members' destructors, the second base's (in line) and
 * the first base's (0x1358d70, a tail call) follow. FUN_005c6e80, slot 1, is
 * the deleting one. */
// NONMATCHING: single-unit 1604 bytes against 2130: the ten arrays' blocks go back through calls of
// FUN_00ebf3f0 there (the link inlines them, tlg_game_array.h); not compared in a module
Object016abc58::~Object016abc58() {}
