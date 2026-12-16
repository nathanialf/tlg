/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7dd0.h"

/* derived name: the complete destructor: the references at +0x50 are
 * released with the block kept, each object of the array at +0x30 is reset
 * (an unsigned counter given to at(int): `movsxd rax, edx`, the count read
 * again at each one)
 * and the array's references released, then the members are torn down,
 * last first, then the base. FUN_00bf9740, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
// NONMATCHING: register assignment: after the two arrays' destructors the base keeps the object
// in rbx for the root's names, the build copies it back to rcx (508 of 546 instructions equal)
Object016b7dd0::~Object016b7dd0()
{
    array50.removeAll();
    for (unsigned i = 0; i < objects30.size(); ++i)
        static_cast<AnimationState *>(objects30.at(i).get())->reset();
    objects30.removeAll();
}
