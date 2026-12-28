/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a98a8.h"
#include "tlg_game_owner006e1870.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004294d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d4650(D_15cb5dd, false);
Name D_57d4654(D_15cb5e6, false);

inline Object016a98a8::Object016a98a8(const Name &name) : Object016c78d0(name)
{
    possibleApproachDistance = FLT_MAX;
    static_cast<Float4A &>(approachOrAttachingDirection) = VECTOR_W;
    approachOrAttachingHeight = FLT_MAX;
    approachOrAttachingDistance = FLT_MAX;
    approachOrAttachingHeightByLiftPa = FLT_MAX;
    approachOrAttachingBaseHeightByLiftPa = FLT_MAX;
    approachOrAttachingAngle = 0.0f;
    approachOrAttachingAngleToHit = 0.0f;
    approachOrAttachingRigidBodyType = -1;
    approachOrAttachingActiveConstraint = 0;
}

/* the record of the class's type, "PlayerAi2SensorExt" (FUN_00423720
 * registers it, 0x427b13), left for Object016b9108's constructor (`mov rax,
 * [0x57d44f0]; mov [0x59458a8], rax` before the constructor's call,
 * 0x4234e0) */
extern Type059458a8 *D_57d44f0;

/* derived name: the creator of Object016a98a8, FUN_00991bf0's shape (the
 * factory FUN_00423720 registers, lea at 0x427af7), in this file for the
 * VECTOR_W its constructor copies: the object's 0x270 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest inlined
 * (EntityExt's +0x28 and +0x30, SensorExt's members and its entry put in
 * the owner's lists by FUN_007b2080, then the records and the class's own
 * members) */
Object016b9108 *FUN_004233f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a98a8));
    D_59458a4.lock();
    D_59458a8 = D_57d44f0;
    return new (memory) Object016a98a8(name);
}

void Object016a98a8::slot9()
{
    approachDummyTargetName.release();
    possibleApproachDistance = FLT_MAX;
    possibleApproachSubType.release();
    approachOrAttachingHeight = FLT_MAX;
    approachOrAttachingDistance = FLT_MAX;
    static_cast<Float4A &>(approachOrAttachingDirection) = VECTOR_W;
    approachOrAttachingHeightByLiftPa = FLT_MAX;
    approachOrAttachingBaseHeightByLiftPa = FLT_MAX;
    approachOrAttachingAngle = 0.0f;
    approachOrAttachingAngleToHit = 0.0f;
    approachOrAttachingSubType.release();
    approachOrAttachingRigidBodyType = -1;
    approachOrAttachingActiveConstraint = 0;
}
