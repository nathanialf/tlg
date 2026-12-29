/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016acfd0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_rotation.h"
#include "tlg_game_up0078e160.h"
#include "tlg_game_upright.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* FUN_007786b0, slot 7 of Object016acfd0: the body at +0x68 takes the pose's rotation and point;
 * while the object is in its transition the rotation is turned upright, then by the blend and the
 * rotation at +0xb0, with the pose's own taken off. The body's result at +0x2170, when there is
 * one, is the hit of the object at +0x70; the direction at +0x100 follows the hit's by the
 * rate at +0xfc, as Object016ad868's slot 17 has it, and the body's point is turned from the
 * pose's up axis to it. */
void Object016acfd0::slot7(Start00774760 *pose)
{
    unknown68->rotDelta.xyzw = pose->rotation80;
    unknown68->posDelta = pose->point90;
    const Float4A &own = pose->rotationd0.xyzw;
    if (IsTransitioning) {
        const Float4A standing = uprighted(own);
        const Float4A blend = FUN_0136b280();
        const Float4A whole =
            product(product(product(standing, blend), unknownb0), unknown68->rotDelta.xyzw);
        const Float4A result = product(Float4A(-own.x, -own.y, -own.z, own.w), whole);
        unknown68->rotDelta.xyzw = result;
    } else {
        unknown24.unknown0 = 1;
    }
    unknown24.unknown4 = 0;
    if (unknown68->sensors.recordC0.hit90.found) {
        unknown70->hit = unknown68->sensors.recordC0.hit90;
        const Float4A &travel = unknown68->unknown14d0.unknown290;
        const float length = sqrtf(travel.x * travel.x + travel.y * travel.y + travel.z * travel.z);
        if (length > 5e-5f)
            unknown70->unknownf0 = travel;
        else
            unknown70->unknownf0 = Vector4(0.0f, 0.0f, 0.0f, 1.0f).floats();
        if (unknown68->unknownae0 & 0x20) {
            const Float4A target = unknown70->hit.unknown40;
            const float rate = unknownfc;
            const Float4A direction = unknown100;
            unknown100 = lerpPoint(target, direction, rate);
            makeUnitOrZero(unknown100);
            const Float4A turn(Object0020d4b0(rotationUp(own), unknown100).rotation.xyzw);
            const Float4A turned = turnedPoint(unknown68->posDelta, turn);
            unknown68->posDelta = turned; /* the body read again behind the turn (0x778bd7) */
        }
        unknown24.unknown4 = 1;
    } else {
        unknown70->unknownf0 = Vector4(0.0f, 0.0f, 0.0f, 1.0f).floats();
    }
}
