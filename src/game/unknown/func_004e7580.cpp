/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa5d8.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016b7c28.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_pose00be3290.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004e7580 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 33 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156f97c[29];
extern const char D_156f999[23];
extern const char D_156f9b0[36];
extern const char D_156f9d4[36];
extern const char D_156f9f8[38];
extern const char D_156fa1e[39];
extern const char D_156fa45[29];
extern const char D_156fa62[34];
extern const char D_156fa84[34];
extern const char D_156faa6[27];
extern const char D_156fac1[15];
extern const char D_156fad0[16];
extern const char D_156fae0[23];
extern const char D_156faf7[20];
extern const char D_156fb0b[19];
extern const char D_156fb1e[19];
extern const char D_156fb31[18];
extern const char D_156ff64[13];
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

Name D_57d9440(D_15c627c);
Name D_57d9444(D_15c62a5);
Name D_57d9448(D_15cb5dd, false);
Name D_57d944c(D_15cb5e6, false);
Name D_57d9450;
Name D_57d9454(D_156f97c, false);
Name D_57d9458(D_15ca408);
Name D_57d9340(D_15cb21f);
Name D_57d945c(D_15cb5dd, false);
Name D_57d9460(D_15abfbb, false);
Name D_57d92c8(D_156f999, false);
Name D_57d9464(D_156f9b0, false);
Name D_57d9468(D_156f9d4, false);
Name D_57d946c(D_15706f8, false);
Name D_57d92cc(D_15701c3, false);
Name D_57d92d0(D_156ff64, false);
Name D_57d92d4(D_15706d9, false);
Name D_57d92d8(D_15706b7, false);
Name D_57d92dc(D_15706cc, false);
Name D_57d9470(D_156f9f8);
Name D_57d9474(D_156fa1e);
Name D_57d92ec(D_156fa45);
Name D_57d9314(D_156fa62);
Name D_57d9310(D_156fa84);
Name D_57d9478(D_156faa6);
Name D_57d92e0(D_156fac1);
Name D_57d92e4(D_156fad0);
Name D_57d92e8(D_156fae0);
Name D_57d92c0(D_156faf7);
Name D_57d92f0(D_156fb0b);
Name D_57d92f4(D_156fb1e);
Name D_57d92c4(D_156fb31);
Name D_57d947c(D_1570079);

/* derived names: slot 29 of the class: +0x3a0 made (0, 0, 0, 1) and +0x3b0
 * this file's VECTOR_W; then, while the animation state played is
 * D_57d92e4 or D_57d92e8, D_57d92ec is asked for (the control commands at
 * +0xd8) once for each of D_57d92d0 (the name at +0x424 then emptied),
 * D_57d92d4, D_57d92d8 and D_57d92dc the name at +0x424 is */
void Object016aa5d8::FUN_004e31c0()
{
    _mm_store_ps(&flight380.frame20.unknown0.x, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    _mm_store_ps(&flight380.frame20.unknown10.xyzw.x, VECTOR_W.v);
    if (playingAnimState == D_57d92e4 || playingAnimState == D_57d92e8) {
        if (name424 == D_57d92d0) {
            reqCtrlCmds.add(D_57d92ec);
            name424.release();
        }
        if (name424 == D_57d92d4)
            reqCtrlCmds.add(D_57d92ec);
        if (name424 == D_57d92d8)
            reqCtrlCmds.add(D_57d92ec);
        if (name424 == D_57d92dc)
            reqCtrlCmds.add(D_57d92ec);
    }
}

/* derived names: the member's part made with its array and the unit's
 * VECTOR_W, then set back as its reset does, the array emptied through the
 * owner its block's header names (0x4e1b55: `movzx ecx, byte [rsi-0x10];
 * xor edi, edi; cmp ecx, 0xa; jne`) */
inline Part016aa5d8_2f0::Part016aa5d8_2f0() : unknown20(VECTOR_W)
{
    unknown0 = 0;
    unknown4 = 0;
    values8.clearOwned();
    unknown20 = VECTOR_W;
}

/* the part's two ints cleared, its array emptied to no capacity, then
 * VECTOR_W */
inline void Part016aa5d8_2f0::reset() /* derived name */
{
    unknown0 = 0;
    unknown4 = 0;
    values8.clear();
    unknown20 = VECTOR_W;
}

/* FUN_01353c60: the member's fields set back, its array emptied to no
 * capacity between them. Kept out of line (NOINLINE, D106): the base calls
 * it at both its sites (0x4e1bfa in the class's constructor, 0x4e33a8 in
 * slot 30) and holds no inlined copy of its body, which costs 180 against
 * the unit's threshold of 225 */
NOINLINE void Member016aa5d8_260::reset() /* derived name */
{
    unknown0 = Vector4(0.0f, 0.0f, 1.0f, 1.0f);
    unknown10 = 0;
    frame20.reset();
    unknown40 = 0;
    unknown48[0] = 0;
    unknown48[1] = 0;
    unknown48[2] = 0;
    part90.reset();
    unknown60 = Vector4();
    unknown70 = Vector4();
    unknown80 = Vector4();
    unknownc0 = Vector4();
    unknownd0 = Vector4();
    unknowne0 = Vector4();
    unknownf0 = Vector4();
    unknown100 = 0;
}

/* 0x4e1910: the base's constructor, the fields made (the arrays each
 * read the thread's heap for their owner's index, the member reset by its
 * call), the kind of character set (14), then slot 9 (reset()) called */
Object016aa5d8::Object016aa5d8(const Name &name)
    : Object016aaa40(name), flyStartOrigin(_mm_setzero_ps()), flyEndOrigin(_mm_setzero_ps()),
      originsRead(false), unknown3f0(0), unknown3f4{1.0f, 1.0f, 1.0f, 4.0f}, unknown404(0.1f),
      unknown408(0), unknown40c{10.0f, 40.0f, 10.0f, 30.0f}, unknown41c(1.7f), unknown420(5.0f)
{
    charaType = 0xe;
    reset();
}

/* FUN_004e2330, slot 7: the base's slot 7 first; then, when the object's
 * node has a model, for each state of its animation graph named
 * "BUTTERFLY_fly_start" or "BUTTERFLY_fly_end", the clip it plays (through
 * its time modifiers) is bound to the node under the mutex of the record at
 * +0xb8 of the object at 0x5938c40 (read again for the unlock, 0x4e25b6),
 * and the root joint's ("jt_Origin") position at the clip's end is kept;
 * the origins marked read either way (Object016aa3c8's slot 7,
 * func_004cd040.cpp, with the mutex added) */
// NONMATCHING: 1126 bytes for 1107 in a mini with func_00503fb0.cpp and joints.cpp (round 1818D,
// 2 compiles): every block is the base's but two. The clip's type walk, as FUN_004c0160's
// (func_004cd040.cpp): the base re-enters the parents' loop without the type's own compare when the
// node is neither type (0x4e254d `mov rsi, rdx` into 0x4e2550) and tests the found node only on the
// parents' path (0x4e256e); the build compares the type again and tests on both paths. The walk as
// `while (played && !played->isKindOf(clip type))` was 1107 bytes but tested on neither path (the
// base's found value is kindOf's object, not known non-null on the parents' path). And the
// component's spill (`mov [rbp-0xb0], rdi`, 0x4e2408) comes before the node's reload in the base,
// after it here. The base class's slot 7 called first is FUN_00501450 (0x4e2355), which the
// symbol Object016aaa40::FUN_001af750 names as 0x1af750 (no row for FUN_00501450)
void Object016aa5d8::FUN_001af750()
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
            const OriginTarget004c0160 targets[2] = {{&D_57d92c0, &flyStartOrigin},
                                                     {&D_57d92c4, &flyEndOrigin}};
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
                    D_5938c40->unknownb8->mutex18.lock();
                    clip->slot9(node);
                    D_5938c40->unknownb8->mutex18.unlock();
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
// block, call, constant and frame slot is the base's; the last part's registers are not (0x4e736a: the base spills
// `this` and has the names' indexes in r15). One comparison of spill weights in RegAllocGreedy, 3.879e-05 against
// 3.890e-05, that one instruction index more round each name's locked release turns: with the empty barrier each
// side of the dword read-modify-writes (the compiler study's question) the function is equal, 400/400
void Object016aa5d8::slot27()
{
    Object016aaa40::slot27();
    if (!node || !node->isKindOf(D_59453d8))
        return;
    Model0148a5e0 *model = FUN_00ca2f80(node);
    if (!model)
        return;
    const Skeleton0148a5e0 skeleton = {model};
    const s16 index = skeleton.jointIndex(D_57d9340);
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
    volume->slot26(D_57d92c8);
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
                     Name(Name::intern(String01331840("Volume.%s.enter", D_57d92c8.string()).text)),
                     sensor->name, held120);
        FUN_00c633b0(D_5938c40->links,
                     Name(Name::intern(String01331840("Volume.%s.leave", D_57d92c8.string()).text)),
                     sensor->name, held120);
    }
}
