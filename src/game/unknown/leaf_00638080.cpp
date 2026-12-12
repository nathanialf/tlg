/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gamecamera.h"

/* FUN_00638080, slot 8 of GameCamera (tlg_game_gamecamera.h): the update.
 * Nothing while the cameras' record follows no node (+0x210). The current
 * parameters are the ones at +0x98, else those at +0xa0, else those at
 * +0x78; the camera keeps a pointer to each of their groups. The volumes
 * (+0x2190) whose node has no parent, or a parent without bit 0 of its
 * word at +0x24, are taken out, the last first. With bit 1 of the
 * registered "cmnFlags" (+0x34) the cameras' two "DebugGeometry" objects
 * are kept at +0x4f08 and +0x4f10, the record read once for each
 * (debugGeometry(), an acquire read: the base reads it again for the
 * second, 0x638308, on the null path too), else both cleared (the flag
 * read once: its else path stores +0x4f08 and joins the store of +0x4f10). Each status word is kept as its "Last"
 * and cleared; then the steps, FUN_00639490 first or, with bit 0 of the
 * registered "funcFlags", last; then the rod's angles in degrees and its
 * length (registered "rodEulerDeg", "rodLength") from +0x2240 and +0x2260. */
void GameCamera::slot8(const Source0061aeb0 *)
{
    if (!cameras28->target210)
        return;
    Object016ac060 *param = reference98.get();
    if (!param) {
        param = (referencea0.get() ? referencea0 : reference78).get();
        if (!param)
            return;
    }
    base = &param->base;
    rod = &param->rod;
    tight = &param->tight;
    gaze = &param->gaze;
    key = &param->key;
    target = &param->target;
    moveVec = &param->moveVec;
    autoAvoid = &param->autoAvoid;
    objAvoid = &param->objAvoid;
    preAvoid = &param->preAvoid;
    narrowAvoid = &param->narrowAvoid;
    preShorten = &param->preShorten;
    camBackAway = &param->camBackAway;
    camSurface = &param->camSurface;
    notice = &param->notice;
    objSensor = &param->objSensor;
    nearCondor = &param->nearCondor;
    nearSoldier = &param->nearSoldier;
    wipe = &param->wipe;

    for (int i = items2190.size() - 1; i >= 0; --i) {
        const Object016b85e0 *parent = items2190.at(i).get()->parent;
        if (!parent || !(parent->unknown24 & 1))
            items2190.removeAt(i);
    }

    const bool debug = (unknown34 & 2) != 0;
    geometries4f08[0] = debug ? debugGeometry(0) : 0;
    geometries4f08[1] = debug ? debugGeometry(1) : 0;

    statusLast = status;
    status = 0;
    statusRodLast = statusRod;
    statusRod = 0;
    statusHitLast = statusHit;
    statusHit = 0;
    statusWipeLast = statusWipe;
    statusWipe = 0;
    statusExtLast = statusExt;
    statusExt = 0;
    errorLast = error;
    error = 0;

    if (!(funcFlags & 1)) {
        FUN_00639490();
        FUN_00638470();
        FUN_0064a1f0();
        FUN_00654580();
        FUN_006551f0();
        FUN_00639070();
    } else {
        FUN_00638470();
        FUN_0064a1f0();
        FUN_00654580();
        FUN_006551f0();
        FUN_00639070();
        FUN_00639490();
    }

    rodEulerDeg[0] = frame2240.unknown0.x * (180.0f / 3.14159265f);
    rodEulerDeg[1] = frame2240.unknown0.y * (180.0f / 3.14159265f);
    rodLength = frame2240.unknown20;
}
