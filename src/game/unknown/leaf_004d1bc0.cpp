/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted057c9390.h"
#include "tlg_game_object016aa4d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_math.h"

/* whether the object named "Condor" is near the point (leaf_00508410.cpp) */
bool FUN_00508410(const Float4Data *point, float radius); /* derived name */

/* derived names: the animation states slot 21 tests */
extern Name D_5307210;
extern Name D_5307248;
extern Name D_530724c;
extern Name D_5307250;
extern Name D_5307254;
extern Name D_5307258;
extern Name D_530725c;
extern Name D_5307260;
extern Name D_5307264;

// NONMATCHING: 494 bytes for 444 in a mini with leaf_005082d0.cpp, leaf_00509d60.cpp,
// leaf_01353730.cpp, float4_points.cpp (2 compiles). The names' chain is the base's. Left: the
// node's position at +0x120 is Object016b85e0's Float4A, read here lane by lane; the base copies
// it as a four-byte aligned struct (`vmovups` at 0x4d1be6; x, y and zw at 0x4d1c6e, the zw one
// 8-byte store), as FUN_004f4b80 does through its view's Float4Data; then the reset block placed
// after the chain and the reference's raise and release as 4f4b80's
void Object016aa4d0::slot21()
{
    const Float4A &position = static_cast<Object016b85e0 *>(unknown28)->unknown120;
    Float4Data point = {position.x, position.y, position.z, position.w};
    if (FUN_00508410(&point, 4.0f) &&
        (D_5307264 == playingAnimState || D_5307260 == playingAnimState ||
         D_530725c == playingAnimState || D_5307258 == playingAnimState ||
         D_5307254 == playingAnimState || playingAnimState == D_5307250 ||
         playingAnimState == D_530724c || playingAnimState == D_5307248 ||
         playingAnimState == D_5307210)) {
        const Float4A &node = static_cast<Object016b85e0 *>(unknown28)->unknown120;
        Float4A raised(node);
        raised.y += 5.0f;
        held260.get()->setPoint10(raised);
        held260.get()->setPoint20(0.0f, -20.0f, 0.0f, 1.0f);
        FUN_005082d0(D_57c9390->managerc8, Ref00503fb0<Counted00c14bc0>(held260.get()));
    } else {
        held260.get()->reset();
    }
}
