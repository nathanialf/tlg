/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016acbe8.h"
#include "tlg_game_object016d1a08.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0076e0c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5817890(D_15cb5dd, false);
Name D_5817894(D_15cb5e6, false);

/* 0x767b40: the character's base built, the members empty, then the two
 * names the carried thing is held by and the constraint's settings; the
 * vectors it starts from are this file's own copies of VECTOR_W (0x5817760) */
Object016acbe8::Object016acbe8(const Name &name) : Object00774560(name), unknown1f0(0.0f)
{
    unknown7c = 0.5f;
    namefc = Name("jt_AttachA", false);
    name100 = Name("boyA_lift_Instance", false);
    setLanes(unknown170, VECTOR_W);
    posDeltaBiasValidRangeStart = 0.1f;
    posDeltaBiasValidRangeEnd = 0.2f;
    held180.clear();
    unknown188 = 0;
    held118.clear();
    unknown150 = -1;
    ConstraintType = 0;
    both1e4 = 0;
    AutoSelectMethod = 0;
    unknown1ec = 0;
    PivotSpace = 0.4f;
    unknown218 = 0;
    unknown220 = 0;
    follow230.unknown0 = _mm_setr_ps(1.0f, 0.0f, 1.0f, 0.0f);
    follow230.unknown18 = 0.01f;
    ImpulseRatio = 1.0f;
    unknown264 = 0;
    unknown200 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
}

/* 0x76c070, slot 9: when slot 22 says so, what the object made is let go:
 * its two objects and the body's at +0x660, then each constraint, its
 * pivots put back to the origin, its bodies let go and the constraint taken
 * out of its node, then both arrays, and the body's state and name */
void Object016acbe8::slot9(const Start00774760 *)
{
    if (!slot22())
        return;
    if (held110.get()) {
        unknown120 = 0;
        held108.clear();
        held110.clear();
        unknown68->held660.clear();
    }
    unknown68->unknownc00->setUnknownb8(unknown68->unknownbf4);
    if (ConstraintType <= 2) {
        const unsigned number = both1e4 ? 2 : 1;
        for (unsigned i = 0; i < number; ++i) {
            ConstraintData *data = constraintData[i].get();
            Object016d1a08 *socket =
                data && data->isKindOf(D_5945c58) ? static_cast<Object016d1a08 *>(data) : 0;
            socket->setPivot(0, VECTOR_W);
            socket->setPivot(1, VECTOR_W);
            constraints.at(i)->clearBodyA();
            constraints.at(i)->clearBodyB();
            FUN_00c5a160(constraints.at(i));
        }
    }
    constraintData.clear(0);
    constraints.clear();
    /* bit 31, which slot 7 adds (0x76aad2), left out */
    const int value = unknown68->unknownb0c & 0x7fffffff;
    unknown68->unknownc00->setUnknown64(value);
    unknown68->name6304.release();
}
