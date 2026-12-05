/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeed0.h"

/* derived name: the complete destructor: the list at +0x98 emptied
 * (FUN_0138c3b0) and the array at +0xd0 emptied to no block, then the
 * members released, last first (the ten Names, the array's block, the
 * list's block), and the base's destructor FUN_00d687e0 as a tail call.
 * FUN_008448d0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016aeed0::~Object016aeed0()
{
    FUN_0138c3b0(&list98);
    arrayd0.clear();
}

/* NONMATCHING _ZN14Object016aeed0C1ERK4Name (0x844410): 25/79, the list's two ints at +0xc8/+0xcc are
 * two dword stores before the array's 16-byte clear at +0xd0 in the base; the build's MemCpyOpt
 * (tryMergingIntoMemset) takes them and the array's three fields into one 24-byte memset (`vmovups
 * [+0xc8]; mov qword [+0xd8]`), 9 bytes short. Lead: what ends the zero run between +0xcc and +0xd0.
 * Measured (round 739C, two-stage rig): the list's constructor out of line in another unit (inlined
 * only at the link) gives the same 24-byte clear: the link stage's MemCpyOpt merges the run too. The
 * scan (MemCpyOptimizer.cpp tryMergingIntoMemset) also stops where IsPointerOffset fails, i.e. where the
 * two stores' GEPs do not share one base operand. */
/* derived name: the constructor (0x844410, called by the creator
 * FUN_00840e30): the base's constructor with its colour, group and id, then
 * the members from the list, the last four names made from "_tag_" (the
 * string copied into the table: literal false) */
Object016aeed0::Object016aeed0(const Name &name)
    : Object016c81c0(name, 0xff707070, 11, 54), ViewerMode(1), DepthTest(1), tag100("_tag_", false),
      tag104("_tag_", false), tag108("_tag_", false), tag10c("_tag_", false), unknown110(0),
      unknown118(0), unknown11c(0)
{
}
