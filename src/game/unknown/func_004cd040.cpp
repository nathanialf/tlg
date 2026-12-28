/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_frame.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa3c8.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_pose00be3290.h"
#include "tlg_game_rotation.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_004cd040 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 31 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156f4df[23];
extern const char D_156f4f6[17];
extern const char D_156f507[30];
extern const char D_156f525[30];
extern const char D_156f543[20];
extern const char D_156f557[26];
extern const char D_156f571[20];
extern const char D_156f585[18];
extern const char D_156f597[17];
extern const char D_156f5a8[23];
extern const char D_156f5bf[10];
extern const char D_156f5c9[17];
extern const char D_156f5da[14];
extern const char D_156f5e8[13];
extern const char D_156f5f5[12];
extern const char D_156f9f8[38];
extern const char D_156fa1e[39];
extern const char D_156fa45[29];
extern const char D_156faa6[27];
extern const char D_1570079[13];
extern const char D_15701c3[12];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca408[10];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d8c90(D_15c627c);
Name D_57d8c94(D_15c62a5);
Name D_57d8c98(D_15cb5dd, false);
Name D_57d8c9c(D_15cb5e6, false);
Name D_57d8ca0;
Name D_57d8ca4(D_156f4df, false);
Name D_57d8ca8(D_15ca408);
Name D_57d8b94(D_15cb21f);
Name D_57d8cac(D_15cb5dd, false);
Name D_57d8cb0(D_15abfbb, false);
Name D_57d8b28(D_156f4f6, false);
Name D_57d8cb4(D_156f507, false);
Name D_57d8cb8(D_156f525, false);
Name D_57d8cbc(D_15706f8, false);
Name D_57d8b2c(D_15701c3, false);
Name D_57d8b30(D_156f543, false);
Name D_57d8b34(D_156f557, false);
Name D_57d8b38(D_156f571, false);
Name D_57d8b3c(D_156f585, false);
Name D_57d8b40(D_156f597, false);
Name D_57d8b44(D_156f5a8, false);
Name D_57d8b54(D_156f9f8);
Name D_57d8cc0(D_156fa1e);
Name D_57d8b50(D_156fa45);
Name D_57d8b90(D_156faa6);
Name D_57d8b48(D_156f5bf);
Name D_57d8b4c(D_156f5c9);
Name D_57d8b20(D_156f5da);
Name D_57d8b58(D_156f5e8);
Name D_57d8b24(D_156f5f5);
Name D_57d8cc4(D_1570079);

/* derived names: the x and the y axes of a rotation (the first two columns
 * of its matrix), each this file's VECTOR_X or VECTOR_Y with the rotation's
 * part added: twice the products, the axis's own lane less twice the other
 * two squares; w the constant's own. Called directly by the joint chains
 * (FUN_013fd580 and its copies read the y axis); called and never inlined
 * in the base, so each is defined over its own parameter types and the
 * callers' declarations (tlg_game_joint_chain.h, leaf_01403320.cpp) stay
 * declarations of another name. */
// NONMATCHING: 18/26: the arithmetic and the order are the base's; the products' operands are
// commuted (the base's `x * y`, `x * z` take x first: by Reassociate's ranks y and z are read
// before x and w there) and the registers differ (w in xmm4, x * y in xmm2); reading y and z
// first gives the operands and moves the registers further (10/26); read in the expression
// itself (y and z first) 5/26, and as products of the doubled y and z 1/26 (the doubling
// then stays in the products)
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it, and 1 draft (round 513D:
 * cause not found; not its address range, its callers' count, its cost or its unit: a single
 * block, cost 80 under the link's threshold of 262 with its bonuses, and with it outside the
 * module every row holds) */
NOINLINE void FUN_01353470(Float4A *axis, const Float4A &rotation) /* derived name */
{
    const float x = rotation.x, y = rotation.y, w = rotation.w, z = rotation.z;
    const float xy = x * y, wy = w * y, yy = y * y;
    const float xz = x * z, wz = w * z, zz = z * z;
    *axis = Float4A(lane(VECTOR_X.v, 0) + 2.0f * (-yy - zz), lane(VECTOR_X.v, 1) + 2.0f * (xy + wz),
                    lane(VECTOR_X.v, 2) + 2.0f * (xz - wy), lane(VECTOR_X.v, 3));
}

// NONMATCHING: 123 of 123 bytes, the base's 26 instructions in its order with its operands (x and z, the
// lanes of the squares, read ahead of y and w); the registers differ (55 bytes): the base has x in xmm0,
// y in xmm1, x * y in xmm2, z in xmm3, w in xmm4
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 6 rowed callers where the base calls it (round 513D: cause not found;
 * not its address range, its callers' count, its cost or its unit: a single block, cost 80 under
 * the link's threshold of 262 with its bonuses, and with it outside the module every row holds) */
NOINLINE void FUN_013533f0(Float4A *axis, const Float4A &rotation) /* derived name */
{
    const float x = rotation.x, z = rotation.z, y = rotation.y, w = rotation.w;
    const float xy = x * y, wx = w * x, xx = x * x;
    const float yz = y * z, zz = z * z, wz = w * z;
    *axis = Float4A(lane(VECTOR_Y.v, 0) + 2.0f * (xy - wz), lane(VECTOR_Y.v, 1) + 2.0f * (-xx - zz),
                    lane(VECTOR_Y.v, 2) + 2.0f * (yz + wx), lane(VECTOR_Y.v, 3));
}

/* FUN_01353240: every field back to its first value (the frames as their
 * constructor makes them, 90 at +0x7c, the names released and the vectors
 * given back) */
void Record01353240::reset()
{
    frame0.reset();
    frame40.reset();
    frame20.reset();
    unknown7c = 90.0f;
    part90.unknown0 = 0.0f;
    part90.unknown4 = 0;
    unknown60 = 0.0f;
    unknown64 = 0.0f;
    unknown68 = 0.0f;
    unknown6c = 0.0f;
    unknown70 = 0.0f;
    unknown74 = 0.0f;
    unknown78 = 0.0f;
    part90.vectors8.clear();
    part90.unknown20 = VECTOR_W;
    name80.release();
    name84.release();
    for (int i = 0; i < 4; ++i)
        unknownc0[i] = Vector4();
    unknown100 = 0;
    unknown110 = VECTOR_W;
    unknown120 = Vector4();
    unknown130 = false;
}

/* derived names: the record's part made with its array and VECTOR_W, then
 * set back */
inline Part01353240_90::Part01353240_90() : unknown20(VECTOR_W)
{
    unknown0 = 0.0f;
    unknown4 = 0;
    vectors8.clearOwned();
    unknown20 = VECTOR_W;
}

/* derived names: both frames made, then set back */
inline Frames016aa3c8_3a0::Frames016aa3c8_3a0()
{
    frame0.reset();
    frame20.reset();
}

/* FUN_004bf730: the base's constructor, the fields made (the arrays each
 * read the thread's heap for their owner's index, the record reset by its
 * call), the kind of character set (12), then slot 9 (reset()) called */
Object016aa3c8::Object016aa3c8(const Name &name)
    : Object016aaa40(name), flyStartOrigin(_mm_setzero_ps()), flyEndOrigin(_mm_setzero_ps()),
      originsRead(false), unknown3e0(0), unknown3e4(0), unknown3e8(0), unknown3f0(_mm_setzero_ps()),
      unknown400(0), unknown408(0), unknown410(_mm_setzero_ps()), unknown420(0),
      unknown424{1.0f, 1.0f, 1.0f, 4.0f}, unknown434(0.1f), unknown438(0),
      unknown43c{10.0f, 40.0f, 10.0f, 30.0f}, unknown44c(1.7f), unknown450(5.0f)
{
    charaType = 0xc;
    reset();
}

/* slot 7: the base's slot 7 first; then, when the object's node has a
 * model, for each state of its animation graph named "BAT_fly_start" or
 * "BAT_fly_end", the clip it plays (through its time modifiers) is bound to
 * the node, and the root joint's ("jt_Origin") position at the clip's end
 * is kept; the origins marked read either way */
// NONMATCHING: 1030 bytes for 1011 in a mini with func_00503fb0.cpp and joints.cpp (9 compiles,
// rounds 1629B, 1633B); every block but one is the base's, registers included (the origin's address
// now read before the pose: the origin named by reference first). Left: the clip's type walk: the
// base enters the walk's parents without the type's own compare again when the node is neither type
// (`mov rsi, rdx; jmp` into the parent loop), its first parent compare peeled into the head, and
// tests the found node once only on the parents' path (`test r14, r14` at 0x4c039e); the build
// compares the type again and tests the found clip on both paths. kindOf's loop written in line
// (stage-1 visible) was worse (49/257, a flag in bl): the walk is the link's inlining of kindOf
void Object016aa3c8::FUN_001af750()
{
    Object016aaa40::FUN_001af750();
    Object016b85e0 *node = this->node;
    if (node && node->isKindOf(D_59453d8)) {
        Skeleton0148a5e0 skeleton = {FUN_00ca2f80(node)};
        if (skeleton.model) {
            CharacterAnimationExt *animation =
                static_cast<CharacterAnimationExt *>(node->component(D_57db090));
            AnimationGraph *graph = animation->graph.get();
            Pose00be3290 pose;
            const OriginTarget004c0160 targets[2] = {{&D_57d8b20, &flyStartOrigin},
                                                     {&D_57d8b24, &flyEndOrigin}};
            for (unsigned i = 0; i < graph->nodes.size(); ++i) {
                for (int j = 0; j < 2; ++j) {
                    AnimationState *state = static_cast<AnimationState *>(graph->nodes.at(i).get());
                    if (!(*targets[j].state == state->name))
                        continue;
                    CustomAnimationClip *clip = 0;
                    for (BhvNode *played = state->node.get(); played;) {
                        clip = static_cast<CustomAnimationClip *>(kindOf(played, D_57fbe40));
                        if (clip)
                            break;
                        if (played->isKindOf(D_57fbeb8))
                            played = static_cast<DeltaTimeModifier *>(played)->node.get();
                    }
                    if (!clip)
                        continue;
                    clip->slot9(node);
                    const int root = skeleton.jointIndex(Name(D_15ca408));
                    Object016c7fb0 *key = clip->dataBind.get();
                    FUN_00be3040(key, &animation->records, node);
                    Entry00be3040 *entry = animation->records.findByHash(key->animName.index);
                    FUN_00be3290(key, &pose, entry ? entry->value : 0, root, clip->duration);
                    Vec4 &origin = *targets[j].origin;
                    origin = pose.translation;
                }
            }
        }
    }
    originsRead = true;
}

extern Type00503fb0 *D_581cb60;          /* derived name: Volume's type (regs) */
void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* slot 27: with a character's model that has the head joint ("jt_Head"), the
 * volumes under the joint let go and a new one put there under the name of
 * the class's sensors: a sphere's shape at the joint, naviSensorRangeR its
 * scale, open all round, its filter naviSensorFilter. It is kept at +0x1a0
 * and its events "Volume.%s.enter" and "Volume.%s.leave" are linked to the
 * object's links */
// NONMATCHING: 370/391 (aligned), 1751 bytes for 1775, in a mini with every callee's unit (round 2226C): every
// block, call, constant and frame slot is the base's; the last part's registers are not (0x4cce2a: the base spills
// `this` and has the names' indexes in r15). One comparison of spill weights in RegAllocGreedy, 3.879e-05 against
// 3.890e-05, that one instruction index more round each name's locked release turns: with the empty barrier each
// side of the dword read-modify-writes (the compiler study's question) the function is equal, 400/400
void Object016aa3c8::slot27()
{
    Object016aaa40::slot27();
    if (!node || !node->isKindOf(D_59453d8))
        return;
    Model0148a5e0 *model = FUN_00ca2f80(node);
    if (!model)
        return;
    const Skeleton0148a5e0 skeleton = {model};
    const s16 index = skeleton.jointIndex(D_57d8b94);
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
    volume->slot26(D_57d8b28);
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
                     Name(Name::intern(String01331840("Volume.%s.enter", D_57d8b28.string()).text)),
                     sensor->name, held120);
        FUN_00c633b0(D_5938c40->links,
                     Name(Name::intern(String01331840("Volume.%s.leave", D_57d8b28.string()).text)),
                     sensor->name, held120);
    }
}
