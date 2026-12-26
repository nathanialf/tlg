/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_member01367690.h"
#include "tlg_game_name.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_record01361d60.h"
#include "tlg_game_slot013672d0.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_006dbd70 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca367[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5814dc0(D_15cb5dd, false);
Name D_5814dc4(D_15cb5e6, false);
Name D_5814cb0(D_15ca367, false);

/* derived name: FUN_013618c0, the member reset in field order: the
 * vectors set to VECTOR_W, the Names released (each only when set:
 * `test rax, rax; je` over the release and the clear), the reference
 * emptied by compare-and-swap and dropped */
void Member01367690::reset()
{
    unknown0 = VECTOR_W;
    ends.from = VECTOR_W;
    ends.to = VECTOR_W;
    unknown30 = VECTOR_W;
    unknown40 = VECTOR_W;
    unknown50 = 0;
    edgeFlags = 0;
    unknown58 = -1;
    name5c.release();
    unknown60 = 0.0f;
    for (int i = 0; i < 6; ++i)
        unknown64[i] = FLT_MAX;
    unknown7c = 0.0f;
    unknown80 = VECTOR_W;
    name90.release();
    unknown94 = FLT_MAX;
    unknown98 = 0;
    referencea0.clear();
    unknowna8 = 0;
    unknownb0 = 0;
    unknownb8 = 0;
    unknownbc = 0;
}

/* derived name: FUN_01361760, the reset of one of Object013672d0's seven
 * records (tlg_game_slot013672d0.h), in field order: the vectors set to
 * VECTOR_W, the plain fields, the name released, then the floats */
void Slot013672d0::FUN_01361760()
{
    unknown0 = VECTOR_W;
    unknown10 = VECTOR_W;
    unknown20 = VECTOR_W;
    unknown30 = 0;
    for (int i = 0; i < 4; ++i)
        unknown34[i] = FLT_MAX;
    unknown44 = 0.0f;
    unknown48 = -1;
    unknown50 = 0;
    unknown58 = Float4(1.0f, 0.0f, 0.0f, 0.0f);
    name68.release();
    unknown6c = FLT_MAX;
    unknown70 = 0;
    unknown74 = 0;
    unknown78 = FLT_MAX;
    unknown7c = 0;
    unknown80 = 0;
    unknown84 = FLT_MAX;
    unknown88 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknown8c[i] = 0.0f;
    unknown9c = FLT_MAX;
    unknowna0 = FLT_MAX;
    for (int i = 0; i < 4; ++i)
        unknowna4[i] = 0.0f;
    unknownb4 = 0;
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * pairs set */
void Record01364660::reset()
{
    velocityXZ = 0.0f;
    velocityXZAngleMS = 0.0f;
    velocityY = 0.0f;
    animationVelocity = 0.0f;
    velocityNorm = 0.0f;
    type = 0;
    trackingPointVelocity = VECTOR_W;
    point30 = VECTOR_W;
    point40 = VECTOR_W;
    unknown50 = 0;
    held58.clear();
    name60.release();
    pair64 = Pair01364660(-1, -1);
    unknown90 = 0;
    unknown6c = -1;
    unknown70 = 0;
    point80 = VECTOR_W;
    pair94 = Pair01364660(0, -1);
    unknown9c = 0;
    unknowna0 = 0;
}

/* derived name: the record of an impulse emptied: its points this file's VECTOR_W, its references
 * dropped, its index -1 and its names released (0x1364c20) */
void Record01364c20::reset()
{
    point0 = VECTOR_W;
    point10 = VECTOR_W;
    point20 = VECTOR_W;
    unknown30 = 0;
    point40 = VECTOR_W;
    held50.clear();
    held58.clear();
    index60 = -1;
    name64.release();
    name68.release();
}

/* derived name: the record emptied, its points this file's VECTOR_W and its
 * distances the largest float */
void Record01361d60::reset()
{
    unknown0 = 0;
    held8.clear();
    held10.clear();
    held18.clear();
    point20 = VECTOR_W;
    pair30.set(FLT_MAX, 0.0f);
    point40 = VECTOR_W;
    for (int i = 0; i < 4; ++i)
        extent50[i] = FLT_MAX;
    distance60 = FLT_MAX;
    distance64 = 0.0f;
    unknown68 = 0;
    distance6c = FLT_MAX;
    distance70 = 0.0f;
    point80 = VECTOR_W;
    point90 = VECTOR_W;
    pointa0 = VECTOR_W;
    pointb0 = VECTOR_W;
    pointc0 = VECTOR_W;
    distanced0 = FLT_MAX;
    unknown104 = 0;
    unknown10c = 0;
    for (int i = 0; i < 8; ++i)
        unknownd4[i] = 0.0f;
    name108.release();
    held110.clear();
    distance118 = FLT_MAX;
    indices11c = Indices01361d60(0, -1);
}

/* derived name: the ground's record built: its members, the name of the type
 * looked for, the reset and the two free points and the int restart() sets
 * too (0x13613c0 to 0x1361435) */
inline Record01364830::Record01364830() : continuationDirectionTime(0.0f)
{
    rigidBodyObjectType = Name("RigidBodyObjectType", false);
    reset();
    point40 = VECTOR_W;
    point50 = VECTOR_W;
    unknown1e8 = 0;
}

inline WallSensor::WallSensor()
{
    clearDetection();
    point90 = VECTOR_W;
    impulseRawMS = VECTOR_W;
    impulseAppliedMS = VECTOR_W;
}

inline VolumeSensor::VolumeSensor()
{
    directionIsDetect = 0;
    directionAngle = 0.0f;
    crouchIsDetect = 0;
    crouchAngle = 0.0f;
    aimIsDetect = 0;
    point20 = VECTOR_W;
    aimBias = 0.0f;
    nearestSensor = 0;
    nearestSensorDistance = FLT_MAX;
}

/* FUN_01360fd0: the seven records built and reset one after the other, the
 * arrays empty, then the whole reset once more */
Object0136a700::Object0136a700()
{
    restart();
}

/* derived name: FUN_01364e80, FUN_0136a700's reset (func_00751590.cpp) with
 * the second record's two free points and its int set besides, and the two
 * arrays emptied with their blocks kept (no capacity test after the counts'
 * clearing, 0x13651cf and 0x1365235) */
void Object0136a700::restart()
{
    record0.reset();
    recordC0.reset();
    recordC0.point40 = VECTOR_W;
    recordC0.point50 = VECTOR_W;
    recordC0.unknown1e8 = 0.0f;
    wall.clearDetection();
    wall.point90 = VECTOR_W;
    wall.impulseRawMS = VECTOR_W;
    wall.impulseAppliedMS = VECTOR_W;
    collider.reset();
    captureCollider.reset();
    impactor.reset();
    volume.directionIsDetect = 0;
    volume.directionAngle = 0.0f;
    volume.crouchIsDetect = 0;
    volume.crouchAngle = 0.0f;
    volume.aimIsDetect = 0;
    volume.point20 = VECTOR_W;
    volume.aimBias = 0.0f;
    volume.nearestSensor = 0;
    volume.nearestSensorDistance = FLT_MAX;
    held538.removeAll();
    names550.removeAll();
}
