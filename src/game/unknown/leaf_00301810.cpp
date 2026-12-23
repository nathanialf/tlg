/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_condorai2slidecontroller.h"
#include "tlg_game_condorai2smallanimalrecognizer.h"
#include "tlg_game_condorbeakcoloranim.h"
#include "tlg_game_object002e3680.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a85e0.h"
#include "tlg_game_object016a8650.h"
#include "tlg_game_object016a8688.h"
#include "tlg_game_object016a8b90.h"
#include "tlg_game_object016a8bc8.h"
#include "tlg_game_object016a8c38.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: FUN_00301810, slot 9: the condor's state put back: the
 * base's, then each part it holds, then its own fields: no path ready and
 * none in use, the motion channel, the two modes' names */
void Object016a8430::reset()
{
    Object016b2930::reset();
    CondorAi2Controller.get()->reset();
    CondorAi2SlideController.get()->reset();
    turnController->reset();
    FUN_003726a0(assumedGaze.get());
    spEdge->reset();
    beakAnim.get()->reset();
    tailLightControl.get()->reset();
    tailPulse->resetAll();
    tailSupport->reset();
    smallAnimalRecognizer->reset();
    FUN_002e3100(activeMove.get());
    pathReady = 0;
    pathMask = 0;
    motionChannel = 0;
    aiModeName = Name();
    movementModeName = Name();
    isPartsChanged = 0;
    for (int i = 0; i < 10; ++i)
        unknown79c[i] = 0;
}
