/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa7d8.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004f3010 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 33 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156fefc[24];
extern const char D_156ff14[18];
extern const char D_156ff26[31];
extern const char D_156ff45[31];
extern const char D_156ff64[13];
extern const char D_156ff71[25];
extern const char D_156ff8a[29];
extern const char D_156ffa7[29];
extern const char D_156ffc4[30];
extern const char D_156ffe2[30];
extern const char D_1570000[29];
extern const char D_157001d[10];
extern const char D_1570027[10];
extern const char D_1570031[14];
extern const char D_157003f[14];
extern const char D_157004d[15];
extern const char D_157005c[15];
extern const char D_157006b[14];
extern const char D_1570079[13];
extern const char D_15701c3[12];
extern const char D_15706b7[21];
extern const char D_15706cc[13];
extern const char D_15706d9[21];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca408[10];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d9a80(D_15c627c);
Name D_57d9a84(D_15c62a5);
Name D_57d9a88(D_15cb5dd, false);
Name D_57d9a8c(D_15cb5e6, false);
Name D_57d9a90;
Name D_57d9a94(D_156fefc, false);
Name D_57d9a98(D_15ca408);
Name D_57d994c(D_15cb21f);
Name D_57d9a9c(D_15cb5dd, false);
Name D_57d9aa0(D_15abfbb, false);
Name D_57d9950(D_156ff14, false);
Name D_57d9aa4(D_156ff26, false);
Name D_57d9aa8(D_156ff45, false);
Name D_57d9aac(D_15706f8, false);
Name D_57d9910(D_15701c3, false);
Name D_57d9914(D_156ff64, false);
Name D_57d9918(D_15706d9, false);
Name D_57d991c(D_15706b7, false);
Name D_57d9920(D_15706cc, false);
Name D_57d9ab0(D_156ff71);
Name D_57d9944(D_156ff8a);
Name D_57d9948(D_156ffa7);
Name D_57d993c(D_156ffc4);
Name D_57d9940(D_156ffe2);
Name D_57d9ab4(D_1570000);
Name D_57d9924(D_157001d);
Name D_57d9928(D_1570027);
Name D_57d992c(D_1570031);
Name D_57d9930(D_157003f);
Name D_57d9934(D_157004d);
Name D_57d9938(D_157005c);
Name D_57d9ab8(D_157006b);
Name D_57d9abc(D_1570079);

extern Type00503fb0 *D_581cb60;          /* derived name: Volume's type (regs) */
void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* slot 27: with a character's model that has the head joint ("jt_Head"), the
 * volumes under the joint let go and a new one put there under the name of
 * the class's sensors: a sphere's shape at the joint, naviSensorRangeR its
 * scale, open all round, its filter naviSensorFilter. It is kept at +0x1a0
 * and its events "Volume.%s.enter" and "Volume.%s.leave" are linked to the
 * object's links */
// NONMATCHING: 370/391 (aligned), 1751 bytes for 1775, in a mini with every callee's unit (round 2226C): every
// block, call, constant and frame slot is the base's; the last part's registers are not (0x4f2dfa: the base spills
// `this` and has the names' indexes in r15). One comparison of spill weights in RegAllocGreedy, 3.879e-05 against
// 3.890e-05, that one instruction index more round each name's locked release turns: with the empty barrier each
// side of the dword read-modify-writes (the compiler study's question) the function is equal, 400/400
void Object016aa7d8::slot27()
{
    Object016aaa40::slot27();
    if (!node || !node->isKindOf(D_59453d8))
        return;
    Model0148a5e0 *model = FUN_00ca2f80(node);
    if (!model)
        return;
    const Skeleton0148a5e0 skeleton = {model};
    const s16 index = skeleton.jointIndex(D_57d994c);
    const int count = model->joints.size();
    if (index < 0 || index >= count)
        return;
    Joint0148a5e0 *joint = model->joints.at(index).get();
    if (!joint)
        return;
    {
        /* gathered first: each is taken out of the joint's children */
        int cursor = 0;
        Array01343a80<Object016b85e0 *> volumes;
        while (Object016b85e0 *child = FUN_00c57870(joint, D_581cb60, &cursor))
            volumes.add(child);
        for (unsigned i = 0; i < volumes.size(); ++i)
            FUN_00c57220(volumes.at(i));
    }
    Object016aed28 *volume =
        static_cast<Object016aed28 *>(FUN_00cbc5a0(D_5945a38, D_581cb60, Name(), 1));
    volume->slot26(D_57d9950);
    volume->slot28(1);
    volume->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    volume->setScale(Float4A(naviSensorRangeR, naviSensorRangeR, naviSensorRangeR, 1.0f));
    volume->slot29(360.0f);
    volume->slot25(naviSensorFilter);
    volume->slot35(4);
    FUN_00c55dd0(volume, joint, 0);
    held1a0.set(volume);
    const Object016b9108 *sensor = held1a0.get();
    if (sensor && sensor->isKindOf(D_581cb60)) {
        FUN_00c633b0(D_5938c40->links,
                     Name(Name::intern(String01331840("Volume.%s.enter", D_57d9950.string()).text)),
                     sensor->name, held120);
        FUN_00c633b0(D_5938c40->links,
                     Name(Name::intern(String01331840("Volume.%s.leave", D_57d9950.string()).text)),
                     sensor->name, held120);
    }
}
