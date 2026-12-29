/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016acfd0.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* FUN_00778370: slot 6 of the vtable at 0x16acfd0: after the body's reset,
 * flags and the object at +0x70 set, the direction at +0x100 set back to
 * (0, 1, 0, 0) and turned back by the argument's rotation; the rotation from
 * the direction to the turned one, taken through the argument's rotation,
 * is the one at +0xc0, after the identity at +0xb0. Not in FUN_00774760's
 * file: that body reaches this one at the link only, so the four 1s at +0x44
 * are one vector store made among this function's own stores (0x778460) */
void Object016acfd0::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknownc = 1;
    unknown24.unknown14 = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown24.unknown28 = 1;
    unknown24.unknown2c = 1;
    unknown70->unknownc8 = 0;
    unknown70->unknown0 = 0.4f;
    unknown70->unknown4[0] = 0.01f;
    unknown70->unknown4[1] = 0.4f;
    const int first = unknown68->unknownb08; /* derived name */
    unknown68->bodyc00.get()->setTargetFilter(first);
    const int second = unknown68->unknownb0c; /* derived name */
    unknown68->bodyc00.get()->setNonContactGroup(second);
    unknown100 = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    const Quaternion &rotation = start->rotationd0;
    const Float4A local =
        turnedPoint(Float4A(0.0f, 1.0f, 0.0f, 0.0f),
                    Float4A(-rotation.xyzw.x, -rotation.xyzw.y, -rotation.xyzw.z, rotation.xyzw.w));
    const Quaternion turn(Object0020d4b0(Float4A(0.0f, 1.0f, 0.0f, 0.0f), local).rotation);
    Quaternion turned;
    FUN_013439c0(&turned.xyzw, &rotation.xyzw, &turn.xyzw);
    unknownb0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion result, relative;
    const Quaternion inverse(-turned.xyzw.x, -turned.xyzw.y, -turned.xyzw.z, turned.xyzw.w);
    FUN_013439c0(&relative.xyzw, &inverse.xyzw, &rotation.xyzw);
    const Float4A &identity = unknownb0;
    const Quaternion identityBack(-identity.x, -identity.y, -identity.z, identity.w);
    FUN_013439c0(&result.xyzw, &relative.xyzw, &identityBack.xyzw);
    unknownc0 = result.xyzw;
}
