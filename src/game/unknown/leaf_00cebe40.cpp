/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived names: passes a counted reference to its argument, held for the
 * call, to FUN_00ce2500 with the member at +0xb0 of the object the
 * pointer at 0x5938c40 holds. The classes are not traced. This is slot 7 of
 * Object00ced570 (tlg_game_object00ced570.h), `this` the argument; its row
 * now carries the member's name, _ZN14Object00ced57012FUN_001af750Ev, which
 * Object016ac7c8's slot 7 calls (leaf_00719ab0.cpp). */
void FUN_00ce2500(CommandQueue05938c40 *queue,
                  const Ref00503fb0<Object016b9108> &reference); /* derived name */

// NONMATCHING: 8/63, 220 bytes for 231: after the call the base drops the
// reference through the argument it kept in r15 and makes the call in two
// places, one for a null argument; the build reads the reference back from
// its stack slot, since the callee is a stand-in here and may write it. The
// callee's body in the module would say that it does not.
void FUN_00cebe40(Object016b9108 *node) /* derived name */
{
    FUN_00ce2500(D_5938c40->queue, Ref00503fb0<Object016b9108>(node));
}
