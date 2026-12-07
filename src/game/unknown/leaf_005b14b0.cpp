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
// NONMATCHING: module probe (with leaf_0135c800, leaf_0135c520, leaf_0135d010, leaf_0135d360, leaf_01358c30,
// leaf_0139e0d0) 136/515, size equal: the base loads 0x16cb1b0 once (`lea r12`) for both vptr stores at +0x190, the
// two classes' identical vtables merged (vtables.derived `merges`); the placeholder virtual destructor of
// Object016cb1a0 keeps them different. With the vtables identical (a throwaway probe) 411/515, first residual Object016abc58's:
// `lea rdi, [rbx+0x720]` before the `vpxor` after the call of 0x135c800 (round 1138B)
Object016abb00::Object016abb00(const Name &name)
    : Object016cb108(name), unknown1cb0(), unknown1cd0(0), unknown1ce0(), unknown1d00(),
      state1d04(), value1d08(), unknown1d0c(), unknown1d10(3), unknown1d60(), unknown1e0c(),
      unknown1e30()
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
