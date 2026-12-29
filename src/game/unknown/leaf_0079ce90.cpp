/* src/game/unknown/leaf_0079ce90.cpp: FUN_0079ce90, slot 9 of the class whose vtable is at 0x16ad9f8. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016ad9f8.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_game_vector.h"

/* The body put where the step has it, moved by what is left of the velocity until the time at +0x140
 * is over, then drawn to the place the body holds by its state: a height (42), a point (43), a second
 * height (44); in state 45 the velocity is dropped and the value at +0x640 of the body eased. The
 * velocity takes the fall's step behind that, its y no higher than +0x124.
 * NONMATCHING: 1340 of 1367 bytes. Equal from the start to 0x79cf51. Open, by address: the two registers of
 * the joint's place exchanged (0x79cf51 to 0x79cf67); the velocity's products, the step beside the sum and
 * not beside what is left (0x79cff2 to 0x79d049); the order of the four stores (0x79d0e6 to 0x79d106); the way to the
 * point, the position negated first (0x79d197 to 0x79d1ce); the step read ahead of the time's store
 * (0x79d2bf, 0x79d2e9); the clamp (0x79d31c to 0x79d329); the velocity read ahead of the fall's step
 * (0x79d354). Refuted (round 2910S): the joint's index as an int (the registers stay exchanged). */
void Object016ad9f8::slot9(const Start00774760 *start)
{
    const Float4A &own = start->rotationd0.xyzw;
    const Float4A &rotation = start->rotation80;
    const s16 joint = start->skeleton.jointIndex(namefc);
    const Vector4 place(start->transforms[joint].transform.position.unaligned());
    Quaternion turn;
    FUN_013439c0(&turn.xyzw, &own, &rotation);
    Float4A turned;
    FUN_01343bb0(&turned, place.floats(), turn.xyzw);
    const float height = turned.y;

    const float gone = ElapsedTime / unknown140;
    const float share = gone < 1.0f ? gone : 1.0f;
    const Placement6000 &placement = unknown68->placement6000;
    const float value = start->unknown58 ? start->unknown58->unknown70 : 0.0f;
    const float length = start->length > 0.0f ? start->length : 0.0f;

    unknown68->rotation.xyzw = rotation;
    const float left = 1.0f - share;
    const Vector0077bac0 velocity(unknown130 + unknown110.x, unknown134 + unknown110.y,
                                  unknown138 + unknown110.z);
    unknown68->position =
        Float4A(start->point90.x + left * (velocity.x * start->unknown4),
                start->point90.y + left * (velocity.y * start->unknown4),
                start->point90.z + left * (velocity.z * start->unknown4), start->point90.w);
    if (placement.hasVelocity)
        unknown68->move(start->unknown4 * placement.velocity);

    Body0077bac0 *body = unknown68;
    if (body->unknown1c18 != body->unknown1c14) {
        unknown144 = length;
        unknown148 = 0.0f;
        unknown14c = unknown154;
        unknown150 = value;
    }
    const float part = share * 0.3f;
    switch (body->unknown1c18) {
    case 42:
        body->position.y += (placement.heightc - height - start->pointe0.y) * share;
        break;
    case 43:
        if (placement.hasPoint)
            body->move(part * Float4A(placement.point.x - body->position.x - start->pointe0.x,
                                      placement.point.y - body->position.y - start->pointe0.y,
                                      placement.point.z - body->position.z - start->pointe0.z,
                                      0.0f));
        break;
    case 44:
        if (placement.hasHeight10)
            body->move(part * Float4A(body->position.x,
                                      placement.height10 - height - start->pointe0.y,
                                      body->position.z, 0.0f));
        break;
    case 45: {
        unknown110 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        if (absolute(unknown150 - value) > 0.00001f) {
            unknown144 = length;
            unknown148 = 0.0f;
            unknown14c = unknown154;
            unknown150 = value;
        }
        unknown148 += start->unknown4;
        float eased = 1.0f;
        if (unknown144 != 0.0f) {
            eased = unknown148 / unknown144;
            eased = eased < 1.0f ? eased : 1.0f;
            eased = eased < 0.0f ? 0.0f : eased;
        }
        unknown154 = unknown14c + (unknown150 - unknown14c) * eased;
        body->unknown640 = unknown154;
        break;
    }
    }

    unknown110 = Float4A(unknown110.x + start->fallStep.x + unknown130,
                         unknown110.y + start->fallStep.y + unknown134,
                         unknown110.z + start->fallStep.z + unknown138, unknown110.w);
    unknown110.y = unknown110.y < unknown124 ? unknown110.y : unknown124;
}
