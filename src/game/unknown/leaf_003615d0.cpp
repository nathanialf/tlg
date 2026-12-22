/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8a90.h"
#include "tlg_game_creation.h"
#include "tlg_game_environment00b9ccb0.h"
#include "tlg_game_object05945a38.h"

/* derived name: the record of CondorEyeColor's type (Object016a8ac8) */
extern Type059458a8 *D_57cf118;

/* CondorEyeControl's defaults (0x361000): the times and the shares, the
 * colour of its own for a forced shift made and set, and the default
 * environment */
Object016a8a90::Object016a8a90(const Name &name)
    : Object016b9108(name), unknown114(0), unknown118(0), unknown11c(0), unknown120(0),
      unknown124(0)
{
    shiftTime.x = 1.0f;
    shiftTime.y = 0.0f;
    eyeColorType = 0;
    tapetumReflect = 0;
    exciteTime = -1.0f;
    trustCall = 0.25f;
    trustStroke = 0.75f;
    attenExcite = 0.17f;
    attenAnimation = 1.0f;
    followSpeed = 6.93f;
    callIntervalTime.x = 0.5f;
    callIntervalTime.y = 0.0f;
    strokeIntervalTime.x = 1.0f;
    strokeIntervalTime.y = 0.0f;
    forceExciteEndTime = -1.0f;
    unknown90 = -1.0f;
    tapetumReflectVal = 150.0f;
    tapetumForceExec = 0;
    tapetumThreshold = 0.1f;
    tapetumCheckTime.x = 1.0f;
    tapetumCheckTime.y = 0.0f;
    tapetumThresholdIrrad = 0.01f;
    held48.clear();
    boyActionFlag = 0;
    unknown84 = 0;
    pauseAutoExcite = 0;
    unknown94 = 0;
    unknown98 = 0;
    unknown9c = 0;
    unknown10c = 0;
    unknowne8 = 9;
    unknown160 = 0;
    unknown164 = 0;
    defaultColorShiftStart = 0.3f;
    defaultColorShiftEnd = 0.2f;
    tapetumReflectColor = Value0134a530(0xffccb06e, 0.1f);
    ocularColorInDark = Value0134a530(0xff1b491a, 0.02f);
    unknown194 = 0;
    enableIrradianceTapetum = 0;
    defaultPointLightIntensityMin = 0.0f;
    defaultPointLightIntensityMax = 0.0f;
    defaultSpotLightIntensityMin = 0.0f;
    defaultSpotLightIntensityMax = 0.0f;
    enableDefaultColorControl = 1;
    debugDisp = 0;
    debugEditColor = 0;
    unknown1a4 = 0;
    unknown1a8 = 0;
    forceShiftFlag = 0;
    Object016a8ac8 *color =
        static_cast<Object016a8ac8 *>(FUN_00cbc5a0(D_5945a38, D_57cf118, Name(), 0));
    helde0.set(color);
    if (helde0.get()) {
        helde0.get()->eyeiris = Value0134a530(0xff5d36a2, 30.0f);
        helde0.get()->tapetum = Value0134a530(0xff85414f, 3.0f);
        helde0.get()->bloomOffset = 0.4f;
    }
    static Name D_57cf310("_default_env", false); /* derived name: the environment's name */
    held50.set(findNamed<Environment00b9ccb0>(D_57cf310, D_59391e8));
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00361ef0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8a90::~Object016a8a90() {}
