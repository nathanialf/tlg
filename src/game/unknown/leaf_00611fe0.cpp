/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_environment05938c40.h"
#include "tlg_game_gamecamera.h"
#include "tlg_game_object01388080.h"

/* derived name: the manager's "camera" (+0x98), the registered class Camera
 * (0x510 bytes): two of its registered fields */
class Camera00611fe0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x228];
    Float4A DOFParams; /* +0x460: registered */
    u8 unknown470[0x60];
    Float4A blackoutParams; /* +0x4d0: registered */
};

/* FUN_00611fe0, the registered "CameraManager" put back (FUN_0060ada0 and
 * FUN_0060dae0 call it): the animation's object marked and given up with the
 * table of what it shows, the status and the command cleared, the fade at 1,
 * the camera's depth of field and blackout the manager's own (unless bit 10
 * of "dbgFlags" keeps them), the blur scale handed to the world's
 * environment, the GameCamera's targets let go, then bit 2 of "dbgFlags"
 * cleared */
void FUN_00611fe0(Cameras057c9390 *self) /* derived name */
{
    if (self->animeObj.get()) {
        self->unknown2b8 = 0;
        self->animeObj.get()->unknown24 |= 0x80;
        self->animeObj.clear();
        self->table2f0.FUN_01343090();
    }
    self->status = 0;
    self->command = 0;
    self->fadeRatio = 1.0f;
    if (D_57c9390->fadeb8)
        D_57c9390->fadeb8->ratio = 1.0f;
    if (!(self->dbgFlags & 0x400))
        static_cast<Camera00611fe0 *>(self->node98)->DOFParams = self->sysDof;
    if (!(self->dbgFlags & 0x400))
        static_cast<Camera00611fe0 *>(self->node98)->blackoutParams = self->sysBop;
    D_5938c40->world->Environment->setUnknown268(self->sysBlurScale);
    static_cast<GameCamera *>(self->camera(0).get())->clearTargets();
    self->dbgFlags &= ~4u;
}
