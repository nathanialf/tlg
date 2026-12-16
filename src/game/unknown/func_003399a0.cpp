/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ba468.h"
#include "tlg_game_pose00be3290.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"

/* derived names: FUN_003399a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 39 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1565941[21];
extern const char D_1565956[22];
extern const char D_156596c[20];
extern const char D_1565980[21];
extern const char D_1565995[21];
extern const char D_15659aa[14];
extern const char D_15659b8[19];
extern const char D_15659cb[19];
extern const char D_15659de[21];
extern const char D_15659f3[17];
extern const char D_1565a04[20];
extern const char D_1565a18[20];
extern const char D_1565a2c[17];
extern const char D_1565a3d[7];
extern const char D_1565a44[7];
extern const char D_1565a4b[18];
extern const char D_1565a5d[19];
extern const char D_1596729[8];
extern const char D_159ee22[16];
extern const char D_159ee32[19];
extern const char D_159ee45[24];
extern const char D_159ee5d[15];
extern const char D_159ee6c[19];
extern const char D_159ee7f[19];
extern const char D_159ee92[16];
extern const char D_159eeb3[21];
extern const char D_159eec8[21];
extern const char D_159eedd[15];
extern const char D_159eeec[20];
extern const char D_159ef00[19];
extern const char D_159ef13[16];
extern const char D_159ef23[15];
extern const char D_15a62ed[7];
extern const char D_15be169[5];
extern const char D_15c83d7[6];
extern const char D_15ca420[7];
extern const char D_15cb254[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57ce1b0(D_15cb5dd, false);
Name D_57ce1b4(D_15cb5e6, false);
Name D_57ce1b8(D_15ca420, false);
Name D_57cdfc4(D_1596729);
Name D_57ce044(D_15a62ed);
Name D_57cdfd8(D_159ee32);
Name D_57cdff4(D_159ee45);
Name D_57cdfdc(D_159ee22);
Name D_57cdffc(D_159ef13);
Name D_57ce004(D_1565941);
Name D_57ce000(D_1565956);
Name D_57ce008(D_156596c);
Name D_57ce00c(D_1565980);
Name D_57ce010(D_1565995);
Name D_57ce014(D_159ef23);
Name D_57ce018(D_15659aa);
Name D_57ce01c(D_15659b8);
Name D_57ce020(D_159eedd);
Name D_57ce024(D_159eeec);
Name D_57cdfe0(D_159ee7f);
Name D_57cdfe4(D_159ee5d);
Name D_57cdfe8(D_159ee6c);
Name D_57cdfec(D_159ef00);
Name D_57cdff0(D_15659cb);
Name D_57ce028(D_159eec8);
Name D_57ce02c(D_159eeb3);
Name D_57ce030(D_159ee92);
Name D_57ce034(D_15659de);
Name D_57cdff8(D_15659f3);
Name D_57ce038(D_1565a04);
Name D_57ce03c(D_1565a18);
Name D_57ce040(D_1565a2c);
Name D_57ce080(D_15cb254);
Name D_57cdfc8(D_15be169);
Name D_57cdfcc(D_1565a3d);
Name D_57cdfd0(D_1565a44);
Name D_57cdfd4(D_15c83d7);
Name D_57ce048(D_1565a4b);
Name D_57ce04c(D_1565a5d);
/* derived name: a vector of the file's own (pool 0x15294b0) */
static const Vector4 D_57ce060(0.01f, 3.5f, 0.01f, 1.0f);

/* the type "AnimationClip" registers (FUN_00bde850, 0xbdfcc1) */
extern Type00503fb0 *D_58b62f8;

/* derived name: the record's lists filled for the key (0xbe2e80, not
 * written; leaf_00be3040.cpp) */
void FUN_00be2e80(Object016c7fb0 *key, Record00be3040 *record, void *argument);

/* derived names: a script C function: on a condor (the first argument) and
 * an animation clip (the second), the clip's key gets a record made for the
 * condor's scene node (when that is a SceneRoot) and its root joint is
 * sampled at the clip's start and at its duration; pushes how far the root
 * moved in z, then the same over the clip's frames when the third argument
 * is set and the clip has frames (else the distance again); 2 results. In
 * this file for its VECTOR_W (0x57ce070, the pose's lanes) */
// NONMATCHING: 999 bytes for 1015 in a mini with func_00503fb0.cpp, leaf_0139e0d0.cpp and
// leaf_00ebf3f0.cpp (round 1878S, three compiles): every block in the base's order (the two
// push arms, the clip's out-slot left unset as at 0x335b32, the pose's twelve stores, the lists'
// frees in line). Left: (1) the record's two heap indices read once through `__tls_get_addr`
// here, twice through fs:[0] in the base (0x335c63, 0x335ca7: the mini's TLS model, as
// leaf_00be3040.cpp's note); (2) the frame: the base lays the three out-slots (-0xd8, -0xe0,
// -0xe8) between the readers and the record (-0x120), the build the record (-0x108) above them
// (alloca order object, reader, clipObject, second, perFrame, third, pose, record in both).
int FUN_00335a90(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Object016b9108 *clipObject;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &clipObject);
    if (!clipObject || !clipObject->isKindOf(D_58b62f8))
        return 0;
    AnimationClip *clip = static_cast<AnimationClip *>(clipObject);
    long perFrame = 0; /* derived name */
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d080(&third, &perFrame);
    Object016c7fb0 *key = clip->dataBind.get();
    Pose00be3290 pose;
    Record00be3040 record;
    Object016b9108 *node = condor->node;
    FUN_00be2e80(key, &record, node && node->isKindOf(D_5948b00) ? node : 0);
    FUN_00be3290(key, &pose, &record, 0, 0.0f);
    const float start = lane(pose.translation, 2);
    FUN_00be3290(key, &pose, &record, 0, clip->duration);
    const float moved = lane(pose.translation, 2) - start; /* derived name */
    pushNumber(state, moved);
    if (perFrame) {
        const int frames = clip->durFrames;
        pushNumber(state, frames > 0 ? moved / frames : moved);
    } else {
        pushNumber(state, moved);
    }
    return 2;
}
