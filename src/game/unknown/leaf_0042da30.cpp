/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_counted00474a20.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9990.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_58143e0; /* derived name: CharacterControllerExt's type */

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);

static const float EPSILON = 1e-5f; /* derived name: as leaf_00206a90.cpp's */

/* slot 16 of SimpleAi2Ext (Object016a9990): while suspended, the suspended
 * control commands that name a ControlCommand (the type D_5814dc8 points
 * to) this thread may use are requested again of the node's
 * CharacterControllerExt; then the accepted commands emptied and the
 * requested ones (reqCtrlCmds) that name a ControlCommand requested of the
 * controller and made the accepted ones; the requested ones emptied. */
// NONMATCHING: mini (func_00503fb0.cpp, func_00cbb000.cpp) 967 bytes against 962, 40/240: the
// thread flag D_16dc098 is read through __tls_get_addr here (`lea rdi; call`) where the base adds
// the initial-exec offset (`mov rax, fs:[0]; add rax, [rip]`), which moves this from r12 to r13
// around the call; and the found object is not tested again after the kind walk (base `test r15,
// r15; je` at 0x42d79f and 0x42d96f: findNamed's open residual, leaf_002a5610.cpp). The command
// read through one reference for both calls (`mov rsi, r13` twice) is the base's. Round 1645B.
void Object016a9990::FUN_0042d660()
{
    if (suspend) {
        if (Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28)) {
            CharacterControllerExt *controller =
                static_cast<CharacterControllerExt *>(node->findComponent(D_58143e0));
            for (unsigned i = 0; i < suspendControlCommands.size(); ++i) {
                const Name &command = suspendControlCommands.at(i);
                if (findNamed<Object016b9108>(command, D_5814dc8))
                    controller->requestControlCommands.addUnique(command);
            }
        }
    }
    acceptCtrlCmds.removeAll();
    if (Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28)) {
        CharacterControllerExt *controller =
            static_cast<CharacterControllerExt *>(node->findComponent(D_58143e0));
        for (unsigned i = 0; i < reqCtrlCmds.size(); ++i) {
            const Name &command = reqCtrlCmds.at(i);
            if (findNamed<Object016b9108>(command, D_5814dc8)) {
                controller->requestControlCommands.addUnique(command);
                acceptCtrlCmds.add(command);
            }
        }
    }
    reqCtrlCmds.removeAll();
}

/* slot 17 of SimpleAi2Ext (Object016a9990), inherited by the vtables at
 * 0x16a8178, 0x16aa3c8, 0x16aa4d0, 0x16aa5d8 and 0x16aa6e0: with a node,
 * the position and heading kept as the last ones, the position taken from
 * the node (+0x120) and the heading made the direction its rotation (+0x140)
 * turns the z axis to, flattened to the ground plane and of unit length
 * (w 1). */
// NONMATCHING: 25/51, the same size (also in a mini with func_00503fb0.cpp): the base loads
// the division's 1.0 from the pool right after the first copy's load (`vmovss xmm2, [0x14d4e60]`
// at 0x42da42); the build loads it next to the division; the operations the same. lastPos and
// lastDirXZ retyped Float4A in the class (as Float4 the copies were vmovups). Round 1645B.
void Object016a9990::FUN_0042da30()
{
    if (Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28)) {
        lastPos = pos;
        lastDirXZ = dirXZ;
        pos = node->unknown120;
        const float x = node->unknown140.x;
        const float y = node->unknown140.y;
        const float z = node->unknown140.z;
        const float w = node->unknown140.w;
        const float inverse = 1.0f / (x * x + y * y + z * z + w * w);
        const float hx = 2.0f * (x * z + y * w) * inverse;
        const float hz = (w * w + z * z - x * x - y * y) * inverse;
        const float lengthSquared = hx * hx + hz * hz;
        float scale = 0.0f;
        if (lengthSquared - EPSILON * EPSILON > 0.0f)
            scale = 1.0f / sqrtf(lengthSquared);
        dirXZ.set(hx * scale, 0.0f, hz * scale, 1.0f);
    }
}
