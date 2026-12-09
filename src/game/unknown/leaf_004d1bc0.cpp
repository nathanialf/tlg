/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted057c9390.h"
#include "tlg_game_object016aa4d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_math.h"

/* whether the object named "Condor" is near the point (leaf_00508410.cpp) */
bool FUN_00508410(const Float4Data *point, float radius); /* derived name */

/* derived names: the animation states slot 21 tests */
extern Name D_57d8e60;
extern Name D_57d8e90;
extern Name D_57d8e8c;
extern Name D_57d8e88;
extern Name D_57d8e84;
extern Name D_57d8e80;
extern Name D_57d8e7c;
extern Name D_57d8e78;
extern Name D_57d8e74;

// NONMATCHING: 462 bytes for 444 in a mini with leaf_005082d0.cpp, leaf_00509d60.cpp,
// leaf_01353730.cpp, float4_points.cpp (round 1639B, 2 compiles). The position's two copies are the
// base's (one unaligned move into the aligned slot; x, y and zw for the raised point). Left: the
// reference's raise and release threaded the other way (here the null pointer's call is a copy of
// its own that skips the release; the base copies the call on the dead-count path and skips only
// the release's null test), and with it the reset block falls into the return where the base
// jumps over the raised arm to it
void Object016aa4d0::slot21()
{
    Float4Data point = static_cast<Object016b85e0 *>(unknown28)->unknown120;
    if (FUN_00508410(&point, 4.0f) &&
        (D_57d8e74 == playingAnimState || D_57d8e78 == playingAnimState ||
         D_57d8e7c == playingAnimState || D_57d8e80 == playingAnimState ||
         D_57d8e84 == playingAnimState || playingAnimState == D_57d8e88 ||
         playingAnimState == D_57d8e8c || playingAnimState == D_57d8e90 ||
         playingAnimState == D_57d8e60)) {
        Float4Data raised = static_cast<Object016b85e0 *>(unknown28)->unknown120;
        raised.y += 5.0f;
        held260.get()->setPoint10(raised);
        held260.get()->setPoint20(0.0f, -20.0f, 0.0f, 1.0f);
        FUN_005082d0(D_57c9390->managerc8, Ref00503fb0<Counted00c14bc0>(held260.get()));
    } else {
        held260.get()->reset();
    }
}
