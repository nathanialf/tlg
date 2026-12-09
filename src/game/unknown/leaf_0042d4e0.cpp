/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9990.h"

/* slot 9 (FUN_0042d4e0): the position and the heading set again (the
 * heading the z axis), then both command arrays emptied (their blocks
 * kept) */
void Object016a9990::reset()
{
    pos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    lastPos = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    dirXZ = FLOAT4_Z;
    lastDirXZ = FLOAT4_Z;
    reqCtrlCmds.removeAll();
    acceptCtrlCmds.removeAll();
}
