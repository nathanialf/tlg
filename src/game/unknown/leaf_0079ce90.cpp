/* src/game/unknown/leaf_0079ce90.cpp: FUN_0079ce90, slot 7 of the class whose vtable is at 0x16ad9f8. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_clamp.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016ad9f8.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_game_vector.h"

/* The body put where the step has it, moved by what is left of the velocity until the time at +0x140
 * is over, then drawn to the place the body holds by its state: a height (42), a point (43), a second
 * height (44); in state 45 the velocity is dropped and the value at +0x640 of the body eased. The
 * velocity takes the fall's step behind that, its y no higher than +0x124. */
void Object016ad9f8::slot7(Start00774760 *start)
{
    const Float4A &own = start->rotationd0.xyzw;
    const Float4A &rotation = start->rotation80;
    const s16 joint = start->skeleton.jointIndex(namefc);
    const Vector4 place((start->transforms + joint)->transform.position.unaligned());
    Quaternion turn;
    FUN_013439c0(&turn.xyzw, &own, &rotation);
    Float4A turned;
    FUN_01343bb0(&turned, place.floats(), turn.xyzw);
    const float height = turned.y;

    const float gone = ElapsedTime / unknown140;
    const float share = gone < 1.0f ? gone : 1.0f;
    const Placement6000 &placement = unknown68->part5f50.placement;
    const float value = start->unknown58 ? start->unknown58->unknown70 : 0.0f;
    const float length = start->length > 0.0f ? start->length : 0.0f;

    unknown68->rotDelta.xyzw = rotation;
    const Vector0077bac0 velocity(unknown130 + unknown110.x, unknown134 + unknown110.y,
                                  unknown138 + unknown110.z);
    const Vector0077bac0 way(velocity.x * start->unknown4, velocity.y * start->unknown4,
                             velocity.z * start->unknown4);
    const float left = 1.0f - share;
    unknown68->posDelta = start->point90 + left * way;
    if (placement.hasVelocity)
        unknown68->move(start->unknown4 * placement.velocity);

    CustomProxyExt *body = unknown68;
    if (body->State != body->PreviousFrameState) {
        const float from = unknown154;
        unknown144 = length;
        unknown14c = from;
        unknown150 = value;
        unknown148 = 0.0f;
    }
    const float part = share * 0.3f;
    switch (body->State) {
    case 42:
        body->posDelta.y += (placement.heightc - height - start->pointe0.y) * share;
        break;
    case 43:
        if (placement.hasPoint) {
            const Vector0077bac0 at(body->posDelta.x + start->pointe0.x,
                                    body->posDelta.y + start->pointe0.y,
                                    body->posDelta.z + start->pointe0.z);
            unknown68->move(part * Float4A(placement.point.x - at.x, placement.point.y - at.y,
                                           placement.point.z - at.z, 0.0f));
        }
        break;
    case 44:
        if (placement.hasHeight10) {
            Vector0077bac0 to(body->posDelta);
            to.y = placement.height10 - height - start->pointe0.y;
            unknown68->move(part * to);
        }
        break;
    case 45:
        unknown110 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        if (absolute(unknown150 - value) > 0.00001f) {
            unknown144 = length;
        }
        easeTo(value, start->unknown4);
        body->limits.unknowne0 = unknown154;
        break;
    }

    unknown110 = Float4A(start->fallStep.x + unknown110.x + unknown130,
                         start->fallStep.y + unknown110.y + unknown134,
                         start->fallStep.z + unknown110.z + unknown138, unknown110.w);
    unknown110.y = unknown110.y < unknown124 ? unknown110.y : unknown124;
}
