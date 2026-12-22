/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* the 41 name tables at 0x17a8330 and the parameter table at 0x17a85c0
 * (FUN_01358c30 binds its names), and the count of live objects */
extern NameTable016cb108 D_17a8330[41];
extern Parameter01358c30 D_17a85c0[103];
extern int D_57fd4a0;

/* FUN_005b05b0: the bases made (the second in line, its own base first),
 * the own members empty, then the tables handed to the first base (the
 * first object binds their names) */
// NONMATCHING: one pair left: the two -1 quadwords at +0x1b18 are one vector in the
// base (0x5b0f9d). They are parted in the constructor of Records005b0d3d's own
// unit in both (the block at +0x1b00 takes the word at +0x1b10 only) and joined
// at the link when both fall in one chunk of 16 stores: here they are the 191st
// and 193rd. Part016abb00's second parted pair (+0x1870) moves them: a class of
// its own for +0x1600..+0x185f, its constructor a call, would leave it whole.
Object016abb00::Object016abb00(const Name &name)
    : PaVariableExt(name), unknown1cc0(), unknown1cd0(0), state1ce0(), unknown1d10(3),
      unknown1d60(), unknown1e0c()
{
    attachParameters(0, D_17a8330, 41, D_17a85c0, 103, &D_57fd4a0);
}

/* FUN_005b14b0, the complete destructor (tlg_game_object016cb1a0.h): the
 * references at +0x1df8 and +0x1e00 emptied by exchange; the members'
 * destructors, the second base's (in line) and the first base's
 * (0x1358d70, a tail call) follow. FUN_005b1ff0, slot 1, is the deleting
 * one. */
// NONMATCHING: written once from the base's order, its residual not worked: single-unit 1823 bytes against 2879, the arrays'
// blocks go back through calls of FUN_00ebf3f0 single-unit (tlg_game_array.h); not compared
Object016abb00::~Object016abb00()
{
    held1df8.clear();
    held1e00.clear();
}
