#include "tlg_types.h"

#include "tlg_game_object016d7a28.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: leaf_0128e2b0.cpp */
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

// NONMATCHING: 751 bytes for 744; 7 of the base's 160 instructions are equal at their own places,
// registers read (round 3070F, in a mini's link).
/* takes the pose's frame and moves it by an offset that follows how far the pose's
 * two spans are from the rest's: half of what is too long, a fifth of what is too short, at 8
 * downward and 6 upward */
void Object016d79a8::FUN_014868f0()
{
    /* one address for its four uses (0x1486921) */
    Vector4Loop &offset = unknowne0;
    frames40.at(0) = unknownd0->frame;

    const Float4A &from = unknownd0->vectors.at(0).floats();
    const Float4A &fromSecond = unknownd0->vectors.at(1).floats();
    const Frame016c1128 *to = unknownd0->frames.begin();
    const Float4A &restFrom = unknownc8->vectors.at(0).floats();
    const Float4A &restFromSecond = unknownc8->vectors.at(1).floats();
    const Frame016c1128 *restTo = unknownc8->frames.begin();

    const float x = to[0].unknown0.x - from.x;
    const float y = to[0].unknown0.y - from.y;
    const float z = to[0].unknown0.z - from.z;
    const float restX = restTo[0].unknown0.x - restFrom.x;
    const float restY = restTo[0].unknown0.y - restFrom.y;
    const float restZ = restTo[0].unknown0.z - restFrom.z;
    const float length = sqrtf(x * x + y * y + z * z);
    const float longer = length - sqrtf(restX * restX + restY * restY + restZ * restZ);
    const float pull = longer * (longer > 0.0f ? 0.5f : 0.2f) / length;

    const float secondX = to[1].unknown0.x - fromSecond.x;
    const float secondY = to[1].unknown0.y - fromSecond.y;
    const float secondZ = to[1].unknown0.z - fromSecond.z;
    const float restSecondX = restTo[1].unknown0.x - restFromSecond.x;
    const float restSecondY = restTo[1].unknown0.y - restFromSecond.y;
    const float restSecondZ = restTo[1].unknown0.z - restFromSecond.z;
    const float secondLength = sqrtf(secondX * secondX + secondY * secondY + secondZ * secondZ);
    const float secondLonger =
        secondLength -
        sqrtf(restSecondX * restSecondX + restSecondY * restSecondY + restSecondZ * restSecondZ);
    const float secondPull = secondLonger * (secondLonger > 0.0f ? 0.5f : 0.2f) / secondLength;

    /* first where the offset is walked to, then the walked offset: made zero ahead of the state's
     * read (0x1486a73, 0x1486a7c), set lane by lane (0x1486b3a to 0x1486b49), given the offset
     * behind the walk (0x1486b8a) */
    Vector4Loop move(_mm_setzero_ps());
    const Track016d7a88 *track = owner;
    const float asked = track->share60() * track->scale80();
    const float weight = asked < 0.0f ? 0.0f : (asked < 1.0f ? asked : 1.0f);
    move.set(weight * (x * pull + secondX * secondPull), weight * (y * pull + secondY * secondPull),
             weight * (z * pull + secondZ * secondPull), 0.0f);
    if (track->isRestarted())
        offset = Vector4Loop(_mm_setzero_ps());
    FUN_0128e2b0(&offset, move, move[1] < 0.0f ? 8.0f : 6.0f, track->step());
    move = offset;

    /* the three sums are made before the first is stored (0x1486ba2 to 0x1486bb9) */
    Float4A &position = frames40.at(0).unknown0;
    const float placedX = move[0] + position.x;
    const float placedY = move[1] + position.y;
    const float placedZ = move[2] + position.z;
    position.x = placedX;
    position.y = placedY;
    position.z = placedZ;
}
