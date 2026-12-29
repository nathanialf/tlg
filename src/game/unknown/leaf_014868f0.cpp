#include "tlg_types.h"

#include "tlg_game_joint_chain.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: two bodies held at a distance: each pose names the two frames its distances are
 * taken between */
struct StretchFrom014868f0 {
    Vector4Loop place;  /* +0x0 */
    Vector4Loop second; /* +0x10 */
};

struct StretchTo014868f0 {
    Vector4Loop place; /* +0x0 */
    Vector4Loop unknown10;
    Vector4Loop second; /* +0x20 */
};

struct StretchPose014868f0 {
    JointFrame frame;                /* +0x0 */
    const StretchFrom014868f0 *from; /* +0x20 */
    u8 unknown28[0x10];
    const StretchTo014868f0 *to; /* +0x38 */
};

struct StretchClock014868f0 {
    u8 unknown0[0x14];
    float step; /* +0x14 */
};

struct StretchState014868f0 {
    u8 unknown0[0x10];
    const StretchClock014868f0 *clock; /* +0x10 */
    u8 unknown18[0x48];
    float unknown60;
    u8 unknown64[8];
    int restarted; /* +0x6c: not zero: the offset starts from zero again */
    u8 unknown70[0x10];
    float unknown80;
};

struct Stretch014868f0 {
    u8 unknown0[0x40];
    JointFrame *frame; /* +0x40 */
    u8 unknown48[0x78];
    const StretchState014868f0 *state; /* +0xc0 */
    const StretchPose014868f0 *rest;   /* +0xc8 */
    const StretchPose014868f0 *pose;   /* +0xd0 */
    u8 unknownd8[8];
    Vector4Loop offset; /* +0xe0 */
};

/* derived names: leaf_0128e2b0.cpp */
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

// NONMATCHING: 754 bytes for 744, 161 instructions for 160; 131 align with registers and frame
// slots hidden (round 3056F, in a mini's link).
/* derived name: takes the pose's frame and moves it by an offset that follows how far the
 * pose's two
 * spans are from the rest's: half of what is too long, a fifth of what is too short, at 8 downward
 * and 6 upward */
void FUN_014868f0(Stretch014868f0 *self)
{
    /* one address for its four uses (0x1486921) */
    Vector4Loop &offset = self->offset;
    *self->frame = self->pose->frame;

    const StretchFrom014868f0 *from = self->pose->from;
    const StretchTo014868f0 *to = self->pose->to;
    const StretchFrom014868f0 *restFrom = self->rest->from;
    const StretchTo014868f0 *restTo = self->rest->to;

    const float x = to->place.v[0] - from->place.v[0];
    const float y = to->place.v[1] - from->place.v[1];
    const float z = to->place.v[2] - from->place.v[2];
    const float restX = restTo->place.v[0] - restFrom->place.v[0];
    const float restY = restTo->place.v[1] - restFrom->place.v[1];
    const float restZ = restTo->place.v[2] - restFrom->place.v[2];
    const float length = sqrtf(x * x + y * y + z * z);
    const float longer = length - sqrtf(restX * restX + restY * restY + restZ * restZ);
    const float pull = longer * (longer > 0.0f ? 0.5f : 0.2f) / length;

    const float secondX = to->second.v[0] - from->second.v[0];
    const float secondY = to->second.v[1] - from->second.v[1];
    const float secondZ = to->second.v[2] - from->second.v[2];
    const float restSecondX = restTo->second.v[0] - restFrom->second.v[0];
    const float restSecondY = restTo->second.v[1] - restFrom->second.v[1];
    const float restSecondZ = restTo->second.v[2] - restFrom->second.v[2];
    const float secondLength = sqrtf(secondX * secondX + secondY * secondY + secondZ * secondZ);
    const float secondLonger =
        secondLength -
        sqrtf(restSecondX * restSecondX + restSecondY * restSecondY + restSecondZ * restSecondZ);
    const float secondPull = secondLonger * (secondLonger > 0.0f ? 0.5f : 0.2f) / secondLength;

    /* first where the offset is walked to, then the walked offset: made zero ahead of the state's
     * read (0x1486a73, 0x1486a7c), set lane by lane (0x1486b3a to 0x1486b49), given the offset
     * behind the walk (0x1486b8a) */
    Vector4Loop move(_mm_setzero_ps());
    const StretchState014868f0 *state = self->state;
    const float asked = state->unknown60 * state->unknown80;
    const float weight = asked < 0.0f ? 0.0f : (asked < 1.0f ? asked : 1.0f);
    move.set(weight * (x * pull + secondX * secondPull), weight * (y * pull + secondY * secondPull),
             weight * (z * pull + secondZ * secondPull), 0.0f);
    if (state->restarted)
        offset = Vector4Loop(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_0128e2b0(&offset, move, move[1] < 0.0f ? 8.0f : 6.0f, state->clock->step);
    move = offset;

    /* the three sums are made before the first is stored (0x1486ba2 to 0x1486bb9) */
    Float4A &position = self->frame->position;
    const float placedX = move[0] + position.x;
    const float placedY = move[1] + position.y;
    const float placedZ = move[2] + position.z;
    position.x = placedX;
    position.y = placedY;
    position.z = placedZ;
}
