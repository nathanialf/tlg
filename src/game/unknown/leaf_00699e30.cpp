/* src/game/unknown/leaf_00699e30.cpp: PointingCamera's change of step (game
 * region; docs/TARGETS.md). */
#include "tlg_game_pointingcamera.h"

/* derived name: goes to another step. Steps 2 to 5 need the second of the
 * cameras' objects and start the follower at +0x190 again from its own
 * place; step 3 lets the object at +0x358 go and takes the instruction's
 * pointingPos, step 5 starts the followers at +0x360, +0x3e0 and +0x460
 * again. The caller at 0x691979 tests the result as an int */
int PointingCamera::FUN_00699e30(int newStep)
{
    switch (newStep) {
    case 1:
        break;
    case 2: {
        if (!cameras()->objects1e8[1])
            return 0;
        unknown310 = 0;
        const Float4 angles(object190.frame80.unknown0);
        object190.unknownE0 = Float4(angles.x, angles.y, angles.z, 1.0f);
        object190.setPlace(object190.unknown130);
        break;
    }
    case 3: {
        if (!cameras()->objects1e8[1])
            return 0;
        unknown310 = 0;
        const Float4 angles(object190.frame80.unknown0);
        object190.unknownE0 = Float4(angles.x, angles.y, angles.z, 1.0f);
        object190.setPlace(object190.unknown130);
        _mm_store_ps(&unknown330.x, instruction528->positionb0.vector());
        unknown340 = 0.0f;
        unknown348 = 0;
        held358.clear();
        break;
    }
    case 4: {
        if (!cameras()->objects1e8[1])
            return 0;
        unknown310 = 0;
        const Float4 angles(object190.frame80.unknown0);
        object190.unknownE0 = Float4(angles.x, angles.y, angles.z, 1.0f);
        object190.setPlace(object190.unknown130);
        break;
    }
    case 5: {
        if (!cameras()->objects1e8[1])
            return 0;
        unknown310 = 0;
        const Float4 angles(object190.frame80.unknown0);
        object190.unknownE0 = Float4(angles.x, angles.y, angles.z, 1.0f);
        object190.setPlace(object190.unknown130);
        unknown510 = 0;
        object360.unknown10 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        object360.unknown20 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        object360.unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        object360.unknown40 = Record00639e80();
        object360.unknown78_0 = 3;
        object3e0.setPlace(instruction528->position60);
        object460.setPlace(instruction528->positiond0);
        break;
    }
    default:
        return 0;
    }
    step = newStep;
    unknown30c = 0.0f;
    unknown314 = 0.0f;
    return 1;
}
