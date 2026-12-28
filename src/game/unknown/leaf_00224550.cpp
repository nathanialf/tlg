/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a78c8.h"

/* _ZN14Object016a78c8D1Ev (row FUN_00224550): the owned objects deleted,
 * the one at +0x908 first, the list at +0x10 emptied (FUN_013475a0), the
 * three arrays emptied to no block, the reference at +0x8a8 emptied; then
 * the members' destructors, last first. The destructor is the class's key
 * function, so this file emits the vtable; FUN_002256d0, slot 1, is the
 * deleting one. */
// NONMATCHING: written once from the base's order, its residual not worked: single-unit 4692 bytes against 4471, the
// owned object's pointer in r15 for r12 from 0x22456f; the references' destructor and clear() are inlined where the
// unit is their only caller (calls to 0x134f620 and FUN_00a93d40 in the base); not compared in the module
Object016a78c8::~Object016a78c8()
{
    delete owned;
    delete object900;
    member10.components.clear();
    pointers858.clear();
    pointers870.clear();
    pointers888.clear();
    held8a8.clear();
}
