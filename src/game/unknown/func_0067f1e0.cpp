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
