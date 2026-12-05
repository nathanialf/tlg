/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"

// NONMATCHING: _ZN14Object016a8830C1ERK4Name (0x344a60): the two arrays' emptying keeps the owner
// lookup's null arm (0x344c6c and 0x344dac: `cmp ecx, 0xa; jne`) where the build folds it, the
// parked reallocation class (docs/NOTES.md, rounds 315E to 334C); and the members' stores: the
// base merges +0x2bc to +0x2c8 (-1, -1, 0, 0) into one constant store and keeps +0x2cc and +0x2d0
// apart, the build makes +0x2c4 to +0x2d3 one zero store (MemCpyOpt's run of zero stores).
/* derived names: the constructor (FUN_00344a60, called by the creator
 * FUN_00344900): the two bases' constructors inlined, the members set,
 * slot 10 run (`call [rax+0x50]`) and
 * the folder named */
Object016a8830::Object016a8830(const Name &name)
    : Object016c7608(name), unknown29c(), name2b8(), unknown2bc(-1), unknown2c0(-1), unknown2c4(0),
      unknown2c8(0), unknown2cc(0), name2d0(), unknown2d4(7.0f)
{
    setTypes();
    folder = Name("ai/condor/common", false);
}
