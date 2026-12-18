/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016abc00.h"
#include "tlg_game_object016bae38.h"
#include "tlg_game_registry00cb8240.h"

extern Name D_598a8f0; /* "_swing_common_param" (func_00d8aca0.cpp) */

/* derived names: slot 5 of the vtable at 0x16c6928 (Object016c6928,
 * tlg_game_object016c81c0.h; written as FUN_0133f330 is, without the
 * object, which it does not read): unless bit 0 of +0x24 of the swings'
 * common parameters (the object "_swing_common_param" of the type at
 * 0x598a628) is set, every SwingExt (the type at 0x598a630) with +0x30 set
 * is stepped by the frame's time (FUN_00d886b0), first marked near or far
 * from the point 2.5 above the node "Condor" when there is one (markFar;
 * the origin otherwise, never read then). */
void FUN_0133f810() /* derived name */
{
    const float elapsed = D_5938c40->unknown19c;
    if (Value005c0fe0::find(D_5945a38, D_598a8f0)->unknown24 & 1)
        return;
    Array01343a80<Object016b9108 *> swings;
    if (!FUN_00cb8240(D_598a630, &swings))
        return;
    const Object016b85e0 *condor =
        static_cast<Object016b85e0 *>(usableNamed(Name("Condor", false)));
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (condor) {
        x = condor->unknown120.x;
        y = condor->unknown120.y + 2.5f;
        z = condor->unknown120.z;
    }
    for (unsigned i = 0; i < swings.size(); ++i) {
        Object016bae38 *swing = static_cast<Object016bae38 *>(swings.at(i));
        if (!swing->unknown30)
            continue;
        if (condor)
            swing->markFar(x, y, z);
        swing->FUN_00d886b0(elapsed);
    }
}
