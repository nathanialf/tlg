/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_frame.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aa4d0.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004dc9e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in declaration order, 45 names,
 * each registered with Name's destructor (0x1331800), and a list, destroyed
 * by the array destructor the compiler writes for it (0x4df110). What reads
 * them is not traced. */

extern const char D_156f672[24];
extern const char D_156f68a[18];
extern const char D_156f69c[31];
extern const char D_156f6bb[31];
extern const char D_156f6da[26];
extern const char D_156f6f4[34];
extern const char D_156f716[34];
extern const char D_156f738[30];
extern const char D_156f756[36];
extern const char D_156f77a[40];
extern const char D_156f7a2[31];
extern const char D_156f7c1[33];
extern const char D_156f7e2[33];
extern const char D_156f803[30];
extern const char D_156f821[28];
extern const char D_156f83d[32];
extern const char D_156f85d[29];
extern const char D_156f87a[10];
extern const char D_156f884[12];
extern const char D_156f890[12];
extern const char D_156f89c[14];
extern const char D_156f8aa[20];
extern const char D_156f8be[9];
extern const char D_156f8c7[11];
extern const char D_156f8d2[11];
extern const char D_156f8dd[14];
extern const char D_156f8eb[13];
extern const char D_156f8f8[12];
extern const char D_156f904[21];
extern const char D_156f919[15];
extern const char D_156f928[34];
extern const char D_156f94a[34];
extern const char D_1570079[13];
extern const char D_15701c3[12];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca408[10];
extern const char D_15ca420[7];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry004dc9e0 { /* derived name */

    Entry004dc9e0(const Name &name) : name(name) {}

    template <size_t N> Entry004dc9e0(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

Name D_57d9000(D_15c627c);
Name D_57d9004(D_15c62a5);
Name D_57d9008(D_15ca420, false);
Name D_57d900c(D_15cb5dd, false);
Name D_57d9010(D_15cb5e6, false);
Name D_57d9014;
Name D_57d9018(D_156f672, false);
Name D_57d901c(D_15ca408);
Name D_57d8f00(D_15cb21f);
Name D_57d9020(D_15cb5dd, false);
Name D_57d9024(D_15abfbb, false);
Name D_57d8e68(D_156f68a, false);
Name D_57d9028(D_156f69c, false);
Name D_57d902c(D_156f6bb, false);
Name D_57d8e6c(D_15706f8, false);
Name D_57d8e70(D_15701c3, false);
Name D_57d8ed8(D_156f6da);
Name D_57d9030(D_156f6f4);
Name D_57d9034(D_156f716);
Name D_57d8ed0(D_156f738);
Name D_57d8ed4(D_156f756);
Name D_57d8e9c(D_156f77a);
Name D_57d8ea8(D_156f7a2);
Name D_57d8ea0(D_156f7c1);
Name D_57d8ea4(D_156f7e2);
Name D_57d9038(D_156f803);
Name D_57d8ef8(D_156f821);
Name D_57d8ef0(D_156f83d);
Name D_57d8ef4(D_156f85d);
Name D_57d8e74(D_156f87a);
Name D_57d8e78(D_156f884);
Name D_57d8e7c(D_156f890);
Name D_57d8e80(D_156f89c);
Name D_57d8e84(D_156f8aa);
Name D_57d8e88(D_156f8be);
Name D_57d8e8c(D_156f8c7);
Name D_57d8e90(D_156f8d2);
Name D_57d8e5c(D_156f8dd);
Name D_57d8e94(D_156f8eb);
Name D_57d8e60(D_156f8f8);
Name D_57d8e98(D_156f904);
Name D_57d903c(D_1570079);
Name D_57d8efc(D_156f919);

static Entry004dc9e0 D_57d8e20[] = {D_57d9030, D_57d9034, D_57d8e9c, D_57d8ea8,
                                    D_57d8ea0, D_57d8ea4, D_57d9038, D_57d8ef8};

Name D_57d8e64(D_156f928);
Name D_57d9040(D_156f94a);

/* FUN_013538d0: every field back to its first value (the frames as their
 * constructor makes them, 90 at +0xa4, the vectors given back, the name
 * and the reference released) */
void Record013538d0::reset()
{
    frame70.reset();
    frame20.reset();
    frame0.reset();
    unknown40 = Vector4();
    unknowna4 = 90.0f;
    for (int i = 0; i < 4; ++i)
        unknown50[i] = 0.0f;
    unknown60 = 0.0f;
    for (int i = 0; i < 4; ++i)
        unknown90[i] = 0.0f;
    unknowna0 = 0.0f;
    tracke0.reset();
    namea8.release();
    heldb0.clear();
    unknownc0 = Vector4();
    unknownd0 = false;
}

/* "BirdAi2Ext"'s constructor (0x4d00b0): the parts built, the script's
 * parameters given their first values, the object's kind 9, slot 9, then
 * the object at +0x260 made */
Object016aa4d0::Object016aa4d0(const Name &name)
    : Object016aaa40(name), unknown214(0), unknown220(0.0f, 0.0f, 0.0f, 0.0f),
      unknown230(0.0f, 0.0f, 0.0f, 0.0f), unknown240(0.0f, 0.0f, 0.0f, 0.0f),
      unknown250(0.0f, 0.0f, 0.0f, 0.0f), unknown270(0.0f, 0.0f, 0.0f, 0.0f),
      unknown280(0.0f, 0.0f, 0.0f, 0.0f), unknown470(0), unknown488(0), unknown48c(-1.0f),
      unknown490(0), baseMotionRatio(1.0f), flyMotionRatio(1.0f), turnSpeedRatio(1.0f),
      forwardFlySpeed(4.0f), param_WalkTimeRndMin(10.0f), param_WalkTimeRndMax(40.0f),
      param_FlyRestTimeRndMin(10.0f), param_FlyRestTimeRndMax(30.0f),
      param_nearEscapeFlyRange(1.7f), param_nearEscapeWalkRange(5.0f), debugFlags(0)
{
    charaType = 9;
    reset();
    held260.set(new Object016cae48);
}

extern Type00503fb0 *D_581cb60; /* derived name: Volume's type (regs) */

/* slot 27: with a character's model that has the head joint ("jt_Head"), a
 * volume put there under the name of the class's sensors: a sphere's shape at
 * the joint, naviSensorRangeR its scale, open all round, its filter
 * naviSensorFilter. It is kept at +0x1a0 and its events "Volume.%s.enter" and
 * "Volume.%s.leave" are linked to the object's links; so are, model or not,
 * the node's "GameObject.%s.enterVolume" and "GameObject.%s.leaveVolume" for
 * the animals' volumes */
void Object016aa4d0::slot27()
{
    Object016aaa40::slot27();
    if (node && node->isKindOf(D_59453d8)) {
        Model0148a5e0 *model = FUN_00ca2f80(node);
        if (model) {
            const Skeleton0148a5e0 skeleton = {model};
            const s16 index = skeleton.jointIndex(D_57d8f00);
            const int count = model->joints.size();
            if (index >= 0 && index < count) {
                Joint0148a5e0 *joint = model->joints.at(index).get();
                if (joint) {
                    Object016aed28 *volume = static_cast<Object016aed28 *>(
                        FUN_00cbc5a0(D_5945a38, D_581cb60, Name(), 1));
                    volume->slot26(D_57d8e68);
                    volume->slot28(1);
                    volume->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
                    volume->setScale(
                        Float4A(naviSensorRangeR, naviSensorRangeR, naviSensorRangeR, 1.0f));
                    volume->slot29(360.0f);
                    volume->slot25(naviSensorFilter);
                    volume->slot35(4);
                    FUN_00c55dd0(volume, joint, 0);
                    sensor1a0.set(volume);
                    const Object016b9108 *sensor = sensor1a0.get();
                    if (sensor && sensor->isKindOf(D_581cb60)) {
                        FUN_00c633b0(
                            D_5938c40->links,
                            Name(Name::intern(
                                String01331840("Volume.%s.enter", D_57d8e68.string()).text)),
                            sensor->name, held120);
                        FUN_00c633b0(
                            D_5938c40->links,
                            Name(Name::intern(
                                String01331840("Volume.%s.leave", D_57d8e68.string()).text)),
                            sensor->name, held120);
                    }
                }
            }
        }
    }
    FUN_00c633b0(
        D_5938c40->links,
        Name(Name::intern(String01331840("GameObject.%s.enterVolume", D_57d8e6c.string()).text)),
        node->name, held120);
    FUN_00c633b0(
        D_5938c40->links,
        Name(Name::intern(String01331840("GameObject.%s.leaveVolume", D_57d8e6c.string()).text)),
        node->name, held120);
}
