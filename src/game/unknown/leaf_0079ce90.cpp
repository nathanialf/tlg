/* src/game/unknown/leaf_0079ce90.cpp: FUN_0079ce90, slot 7 of the class whose vtable is at 0x16ad9f8. */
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
 * velocity takes the fall's step behind that, its y no higher than +0x124.
 * NONMATCHING: 1355 of 1367 bytes. Open, by address: the velocity's products in x and y (0x79d023 to
 * 0x79d02f: the sum times the step, then what is left times that; here what is left times the step is made
 * once for both, z is the base's), and by it the order of the sums from 0x79cfd8, the value's register
 * (xmm1, here xmm11) and the registers up to 0x79d295; the step read in each arm (0x79d2bf, 0x79d2e9) and
 * the length read again behind the time's store (0x79d309), here read in the second arm. Refuted: the
 * joint's index as an int; the way of the step made whole, each lane multiplied as it is summed; the
 * grouping of the products written lane by lane; the whole way less its share; the time moved on by a
 * statement in each arm (the first arm adds nothing); the moves of states 43 and 44 by the link's
 * operator+(const Vector0077bac0 &, Float4A) (the way stays first at 0x79d1e2). */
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
    const Placement6000 &placement = unknown68->placement6000;
    const float value = start->unknown58 ? start->unknown58->unknown70 : 0.0f;
    const float length = start->length > 0.0f ? start->length : 0.0f;

    unknown68->rotation.xyzw = rotation;
    const float left = 1.0f - share;
    const Vector0077bac0 velocity(unknown130 + unknown110.x, unknown134 + unknown110.y,
                                  unknown138 + unknown110.z);
    const Vector0077bac0 way(velocity.x * start->unknown4, velocity.y * start->unknown4,
                             velocity.z * start->unknown4);
    unknown68->position = Float4A(start->point90.x + left * way.x, start->point90.y + left * way.y,
                                  start->point90.z + left * way.z, start->point90.w);
    if (placement.hasVelocity)
        unknown68->move(start->unknown4 * placement.velocity);

    Body0077bac0 *body = unknown68;
    if (body->unknown1c18 != body->unknown1c14) {
        const float from = unknown154;
        unknown144 = length;
        unknown14c = from;
        unknown150 = value;
        unknown148 = 0.0f;
    }
    const float part = share * 0.3f;
    switch (body->unknown1c18) {
    case 42:
        body->position.y += (placement.heightc - height - start->pointe0.y) * share;
        break;
    case 43:
        if (placement.hasPoint) {
            const Vector0077bac0 at(body->position.x + start->pointe0.x,
                                    body->position.y + start->pointe0.y,
                                    body->position.z + start->pointe0.z);
            unknown68->move(part * Float4A(placement.point.x - at.x, placement.point.y - at.y,
                                           placement.point.z - at.z, 0.0f));
        }
        break;
    case 44:
        if (placement.hasHeight10)
            unknown68->move(part * Float4A(body->position.x,
                                           placement.height10 - height - start->pointe0.y,
                                           body->position.z, 0.0f));
        break;
    case 45: {
        unknown110 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        float &time = unknown148;
        if (absolute(unknown150 - value) > 0.00001f) {
            unknown144 = length;
            time = 0.0f;
            unknown14c = unknown154;
            unknown150 = value;
        }
        time += start->unknown4;
        const float to = unknown150;
        const float eased = unknown144 != 0.0f ? clampBetween(time / unknown144, 0.0f, 1.0f) : 1.0f;
        unknown154 = unknown14c + (to - unknown14c) * eased;
        body->unknown640 = unknown154;
        break;
    }
    }

    unknown110 = Float4A(start->fallStep.x + unknown110.x + unknown130,
                         start->fallStep.y + unknown110.y + unknown134,
                         start->fallStep.z + unknown110.z + unknown138, unknown110.w);
    unknown110.y = unknown110.y < unknown124 ? unknown110.y : unknown124;
}
