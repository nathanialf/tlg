/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb5b8.h"

/* PointingCameraParam's defaults, every registered field in order (the
 * gaps at +0x1d4 and +0x238 are padding) */
Object016cb5b8::Object016cb5b8(const Name &name)
    : Object016b9108(name), Common_collRadius(0.1f), Zoom_fovOfs(-20.0f), Zoom_waitTimer(0.2f),
      Zoom_inTimer(0.5f), Zoom_stayTimer(0.5f), Zoom_outTimer(0.5f), GazeTrico_readyTime(0.5f),
      GazeTrico_interpIn(1.0f), GazeTrico_time(1.0f), GazeTrico_interpOut(1.0f),
      GazeTrico_yawOfsDeg(0.0f), GazeTrico_addRodLength(0.0f), ChasePulse_flags(0),
      ChasePulse_gazeInterpVel(0.2f), ChasePulse_gazeOfsDist(0.4f), ChasePulse_gazeOfsYawDeg(10.0f),
      ChasePulse_gazeRodLength(1.5f), ChasePulse_gazeRodPitchDeg(0.0f), ChasePulse_chaseDelay(0.2f),
      ChasePulse_chaseTime(0.3f), ChasePulse_chaseRodInterp(0.3f), ChasePulse_gazeTime(0.5f),
      ChasePulse_backTime(0.5f), EyeContact_interpIn(1.0f), EyeContact_interpOut(1.0f),
      EyeContact_yawRangeDeg(5.0f), EyeContact_addRodLength(1.0f), EyeContact_pitchMax(45.0f)
{
}
