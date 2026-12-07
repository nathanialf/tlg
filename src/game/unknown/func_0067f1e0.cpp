/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gamecamera.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0067f1e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 2 names from
 * strings, each registered with Name's destructor (0x1331800), and a list,
 * destroyed by the array destructor the compiler writes for it (0x67f4d0).
 * What reads them is not traced. */

extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca28d[10];
extern const char D_15cb0f3[13];
extern const char D_15cb254[8];
extern const char D_15cb25c[10];
extern const char D_15cb266[10];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5813570(D_15cb5dd, false);
Name D_5813574(D_15cb5e6, false);

static Name D_5813450[] = {Name(D_15cb254), Name(D_15cb25c), Name(D_15cb266), Name(D_15ca28d),
                           Name(D_15ca283), Name(D_15ca27a), Name(D_15cb0f3)};

/* derived names: the position and the rotation of the node's joint that the
 * name names, each written where its pointer is not null; false when the
 * node has no such joint (0x2e2 bytes, not written) */
bool FUN_00613620(Object016b85e0 *node, const Name *name, Float4A *position,
                  Float4A *rotation); /* derived name */

/* derived names: the rotation the camera follows: its node's own (+0x140),
 * or with bit 3 of +0x21fc that of the node's joint named at +0x2100 when
 * the node is of D_59453d8's type; once a joint has been read (+0x2334) the
 * rotation is turned so that its z axis keeps to the turned x axis
 * (FUN_00208b90 from one to the other); written to `rotation`, this file's
 * VECTOR_W when there is no node. */
// NONMATCHING: equal in a mini with func_00503fb0.cpp (round 1163E), 25/156 in the whole module at the gate
// (land1182): its float constants are read from other pool entries there; not looked at further
void FUN_0067ed00(Float4A *rotation, GameCamera *camera) /* derived name */
{
    const Float4Data w = reinterpret_cast<const Float4Data &>(VECTOR_W);
    *rotation = w;
    Object016b85e0 *node = camera->reference22e0.get();
    if (!node)
        return;
    if (!(camera->unknown21fc & 8)) {
        *rotation = node->unknown140;
    } else if (node->isKindOf(D_59453d8)) {
        FUN_00613620(node, &camera->target2100->name8, 0, rotation);
        camera->unknown2334 = 1;
    }
    if (camera->unknown2334) {
        Object0020d4b0 arc;
        Float4A z;
        FUN_01343bb0(&z, reinterpret_cast<const Float4Data &>(VECTOR_Z), *rotation);
        Float4A x;
        FUN_01343bb0(&x, reinterpret_cast<const Float4Data &>(VECTOR_X), *rotation);
        FUN_00208b90(&arc, z.x, z.y, z.z, x.x, x.y, x.z);
        rotateBy(*rotation, reinterpret_cast<const Float4A &>(arc.rotation));
    }
}

extern const char D_15cb21f[8];

/* derived names: the joint the name names in the model of the object in
 * the cameras' slot (leaf_00613440.cpp) */
Joint0148a5e0 *FUN_00613520(Cameras057c9390 *self, u32 slot, const Name *name); /* derived name */

/* derived name: the height of the "jt_Head" joint of the model in the
 * cameras' slot 0, this file's VECTOR_W.y when there is none */
static inline float headHeight(Cameras057c9390 *cameras)
{
    const Name head(D_15cb21f);
    float y = reinterpret_cast<const Float4Data &>(VECTOR_W).y;
    Joint0148a5e0 *joint = FUN_00613520(cameras, 0, &head);
    if (joint)
        y = joint->point1c0().y;
    return y;
}

/* derived names: the point the camera looks from: its point (+0x22b0)
 * raised by the target's height (none for a target whose +0x4 is set) and
 * set off by the distance at +0x68 of the record at +0x20e0 along z, the
 * offset turned by the camera's rotation (+0x22d0); when bit 0 of the
 * object at +0x60 is set and the target's +0x4 is 0, the point with its y
 * the height of the "jt_Head" joint of the cameras' slot 0 instead
 * (this file's VECTOR_W.y when there is none); written to `out` */
// NONMATCHING: 13/102, 399 for 404 bytes, the blocks in the base's order: the base copies the head's y as an
// integer (VECTOR_W.y and the joint's +0x1c4 through one stack slot) and writes x, z, w, then y as four
// dwords (the build: a float, x, y, then z and w as one qword; lead: the camera's point as a Float4 copied to
// `out` and its y replaced, which needs +0x22b0 split out of the array the constructor value-initialises);
// the zero of the height is made at the top, where the base makes it in each arm.
void FUN_0067eb60(Float4 *out, GameCamera *camera) /* derived name */
{
    const Target0067ed00 *target = camera->target2100;
    const float *point = camera->unknown22b0;
    if ((camera->reference60.get()->flags24 & 1) && target->unknown4 == 0) {
        const float y = headHeight(camera->cameras28);
        *out = Float4(point[0], y, point[2], point[3]);
        return;
    }
    const float height = target->unknown4 == 0 ? target->height20 : 0.0f;
    Float4A turned;
    FUN_01343bb0(&turned, Float4A(0.0f, height, camera->settings20e0->distance68, 1.0f),
                 reinterpret_cast<const Float4A &>(camera->rotation22d0));
    *out = Float4(turned.x + point[0], turned.y + point[1], turned.z + point[2], point[3]);
}

/* derived name: the z axis of a rotation of any length (the third column of
 * its matrix over its squared length) */
static inline Float4 zAxisOf(const Float4A &q)
{
    const float x = q.x, y = q.y, z = q.z, w = q.w;
    const float s = 1.0f / (x * x + y * y + z * z + w * w);
    return Float4(2.0f * (x * z + w * y) * s, 2.0f * (y * z - w * x) * s,
                  (w * w - x * x - y * y + z * z) * s, 1.0f);
}

/* derived names: the camera's forward direction (+0x2490), the z axis of its
 * rotation (+0x2320); when it follows the node of the cameras' slot 0 or its
 * target's +0x4 is 6, the rotation is first turned so that its y axis keeps
 * to this file's VECTOR_Y (FUN_00208b90 from the one to the other) and the
 * z axis is the turned rotation's. The rotation's squares and the scale over
 * its squared length are made once, before the tests, for both axes. */
// NONMATCHING: 14/118 single-file, 507 bytes for 523, frame 0x48 as the base's (round 1577C, 6 compiles).
// Held: the squares and the scale before the tests; the two products both axes use made after the
// test's bool, so the merge block is threaded into the slot-0 arm (`vmulss xmm10/xmm11` in both); one
// store of the four lanes after the arms. Left: (1) the arc's copy: `vmovaps` here, two qwords into
// four dwords in the base (16 bytes of the shortfall). Measured (compile 6): the arc handed back by
// value from an inline function as an integer-class value (a union of four floats and four words)
// gives the base's copy (525 bytes, 25/118) but merges the arc's slot with the copy's (frame 0x38);
// it cast the arc's address for FUN_00208b90 and is not kept. Lead: Object0020d4b0
// (tlg_game_mover0059d4e0.h) itself that integer-class value, built here and passed by value to the
// product's helper (FUN_0075cee0's note: passed by value, the slots stay apart). (2) the registers
// (the scale in xmm4 and its double in xmm8 in the base).
void FUN_0067efd0(GameCamera *camera) /* derived name */
{
    const Float4A &rotation = camera->rotation2320;
    const float x = rotation.x, y = rotation.y, z = rotation.z, w = rotation.w;
    const float xx = x * x, yy = y * y, zz = z * z, ww = w * w;
    const float s = 1.0f / (xx + yy + zz + ww);
    const float s2 = 2.0f * s;
    const bool level = camera->reference22e0.get() == camera->cameras28->objects1e8[0] ||
                       camera->target2100->unknown4 == 6;
    const float yz = y * z, wx = w * x; /* both axes use them */
    Float4 forward;
    if (level) {
        const Float4Data &level = reinterpret_cast<const Float4Data &>(VECTOR_Y);
        Object0020d4b0 arc;
        FUN_00208b90(&arc, s2 * (x * y - w * z), (ww - xx + yy - zz) * s, s2 * (yz + wx), level.x,
                     level.y, level.z);
        const Float4A turn(arc.rotation);
        Float4A turned;
        FUN_013439c0(&turned, &turn, &rotation);
        forward = zAxisOf(turned);
    } else {
        forward = Float4(s2 * (x * z + w * y), s2 * (yz - wx), (ww - xx - yy + zz) * s, 1.0f);
    }
    camera->forward2490 = forward;
}
