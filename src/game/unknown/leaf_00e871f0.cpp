/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016be130.h"

/* FUN_00e871f0, the constructor: the scene node's, the link cleared, the
 * registered fields' defaults (the rate (10, 1, 1) and the maximum velocity
 * 100 one 16-byte store from 0x1548650), the arrays empty, the references
 * none; then the emitter is put in the game's list of them with a
 * reference to itself (0xe8739b to 0xe87582; Emitters05938c40::add) */
// NONMATCHING: 968 bytes against 951 in a mini with leaf_0139e0d0.cpp (round 1854D, 2 compiles): the
// fields, the arrays, the list's add and its lock are the base's; left: (1) colorEnd's four 0xff bytes
// one dword here (MemCpyOpt's memset of four equal byte stores), apart in the base (0xe872a0); (2) the
// drop's null test of `this` (0xe87510) folded here with the raise's: here the unit inlines the add
// (the try-lock's inlining deferred into the constructor), in the base the add was still a call at the
// unit stage (the raise's test gone, the drop's on the reference read back after the call), joined by
// the link; (3) `this` in r13 here, rbx in the base
Object016be130::Object016be130(const Name &name)
    : Object016b85e0(name), emitFlags(5), rate{10.0f, 1.0f, 1.0f}, maxVelocity(100.0f),
      scaleVelocity(1.0f), softDepth(0.01f), particle(0), life{1.0f, 0.0f}, blendMode(0),
      fadeInOut{0.0f, 0.0f}, colorStart(0xff, 0xff, 0xff, 0, 1.0f),
      colorEnd(0xff, 0xff, 0xff, 0xff, 1.0f), sizeStart{0.0f, 0.0f}, sizeEnd{0.0f, 0.0f},
      perturbeNormal{0.0f, 0.0f}, command(0), state32c(0)
{
    D_5938c40->emitters->add(AtomicRef0045c470<Object016be130>(this));
}
