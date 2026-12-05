/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b92a0.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the two targets the constructor below makes
 * (`mov rsi, [0x5945c20]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_5945c20;

/* derived name: the constructor: the base built from the name, its int at
 * +0x50 set to 4 (the base's 8 left dead, as 0xcd6690 leaves its three),
 * the references and the ints cleared, then each target made as an object
 * of its type under the empty name and pointed back at this object */
// NONMATCHING: the unroll class: the unit stage unrolls the two-target loop fully (687 bytes, the base 411 with the
// loop kept: `inc r13; cmp r13, 2; jne`); everything else as the base. The unrolled cost there is within 150
// (LoopUnrollPass.cpp:820 of 3.7.1), the base's was not: some part of the body was larger at its unit stage
Object016b92a0::Object016b92a0(const Name &name) : Object00ced570(name), broken(0), userData(0)
{
    unknown50 = 4;
    for (int i = 0; i < 2; ++i) {
        targets[i].set(D_5945a38->object(Name(), D_5945c20));
        targets[i].get()->unknown38 = this;
    }
}
