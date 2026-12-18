/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"

/* derived names: the script C function "Ai2DispString" (its registration
 * string, FUN_002212a0 at 0x223ab1): as FUN_003e1f00, for a command of the
 * class at 0x16a8fe8: the point from the second argument (FUN_00c8edb0),
 * the text's name from the third (FUN_00c91140), the value from the fourth
 * and, with five arguments or more, the alignment's name from the fifth
 * (the count read once, before the first reader: `cmp r12d, 5; jl` at
 * 0x3e1dd7). Returns 0. */
// NONMATCHING: 35/203, 940 bytes for 956, in the mini with the callees' units (leaf_00c91140, leaf_00c8d080,
// leaf_003e4440, leaf_013bad90, leaf_00d66e30, leaf_013baad0, func_00503fb0 and the m.sh set; the rowed
// sibling FUN_003e1f00 equal there). Every call and store is the base's; left, register assignment and
// two values the base keeps: (1) the alignment's temporary Name: the base forms its entry's count
// address once (`lea rdi, [rcx+rax+0x10]` at 0x3e1c9f, after the raise) and releases through it after
// the old name's release (spilled at -0x108), where this build forms it again from the index: one GEP
// for the two atomics in the base (CodeGenPrepare 3.7.1 does not sink an atomicrmw's address), two
// here: GVN ran on the assignment after jump threading had joined the two `index != 0` tests in the
// base; (2) the text's address (+0x14) formed with the constructor's stores and spilled (-0x100), and
// the second reader's 1 in ebx from before the intern (0x3e1c7a). Measured: the constructor out of
// line in leaf_0134f330.cpp is not inlined by the link (710 bytes). Lead: the constructor's own
// passes before it is inlined (C1 calling C2, or the assignment through a member function of Name).
int FUN_003e1b40(lua_State *state) /* derived name */
{
    if ((D_5938c40->unknowne8->flags6c & 8) && D_5938c40->unknown1f4 != 0) {
        const int count = argumentCount(state);
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        Object016b2930 *holder = static_cast<Object016b2930 *>(object);
        if (holder && holder->isKindOf(D_5829020)) {
            Object016a8fe8 *command = new Object016a8fe8;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8edb0(&second, &command->point20);
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c91140(&third, &command->text14);
            long value = 0;
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d080(&fourth, &value);
            command->unknown10 = (int)value;
            if (count >= 5) {
                ArgumentReader00c8c290 fifth(state, 4);
                FUN_00c91140(&fifth, &command->align30);
            }
            holder->commands.add(Ref00503fb0<Command003e4440>(command));
        }
    }
    return 0;
}
