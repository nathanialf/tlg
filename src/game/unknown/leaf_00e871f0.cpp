/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016be130.h"

/* FUN_00e871f0, the constructor: the scene node's, the link cleared, the
 * registered fields' defaults (the rate (10, 1, 1) and the maximum velocity
 * 100 one 16-byte store from 0x1548650), the arrays empty, the references
 * none; then the emitter is put in the game's list of them with a
 * reference to itself (0xe8739b to 0xe87582; Emitters05938c40::add) */
// NONMATCHING: 935 bytes against 951 in a mini with leaf_0139e0d0.cpp and the emitters' add() handing the
// reference to the list's add by reference, its instance in another unit (tlg_game_objectlist_add.h; not in
// the tree) (round 2194F, 1 compile): every instruction is the base's but colorEnd's four 0xff
// bytes, one dword here (MemCpyOpt's memset of four equal byte stores), apart in the base (0xe872a0 to
// 0xe872b5, the only four in a row of the game's text)
Object016be130::Object016be130(const Name &name)
    : Object016b85e0(name), emitFlags(5), rate{10.0f, 1.0f, 1.0f}, maxVelocity(100.0f),
      scaleVelocity(1.0f), softDepth(0.01f), particle(0), life{1.0f, 0.0f}, blendMode(0),
      fadeInOut{0.0f, 0.0f}, colorStart(0xff, 0xff, 0xff, 0, 1.0f),
      colorEnd(0xff, 0xff, 0xff, 0xff, 1.0f), sizeStart{0.0f, 0.0f}, sizeEnd{0.0f, 0.0f},
      perturbeNormal{0.0f, 0.0f}, command(0), state32c(0)
{
    D_5938c40->emitters->add(AtomicRef0045c470<Object016be130>(this));
}
