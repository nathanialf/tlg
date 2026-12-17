/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7d80.h"

/* derived names: slot 3 of the vtable at 0x16c7d80 and, through the thunk
 * 0x13747f0 (this - 0x38, the body inlined), slot 0 of the base at +0x38:
 * the int at +0x48 and the two after +0x78 cleared, +0x80 set to 1, the
 * pair at +0x68 cleared when its second is set; returns 1. The class's key
 * function: this unit emits its vtable and its destructors FUN_01395970
 * (slot 0) and FUN_01395aa0 (slot 1, the deleting one, the body in line). */
// NONMATCHING: FUN_01375590 (and its thunk FUN_013747f0): the pair's test
// is `cmp qword [rdi+0x70], 0` here, the base loads it first (`mov rax,
// [rdi+0x70]; test rax, rax`), 53 bytes for 55; reading the pair before the
// stores keeps the folded compare and moves it first (round 1026C)
int Object016c7d80::slot0(Context01375860 *)
{
    unknown48 = 0;
    unknown7c = 0;
    unknown80 = 1;
    unknown78 = 0;
    queue50.clear();
    return 1;
}
