/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object00774760.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: Object016acfd0's own float at +0xfc and direction at +0x100 */
struct Object00778370 : public Object00774760 { /* derived name */
    float unknownfc;                            /* +0xfc */
    Float4A unknown100;                         /* +0x100 */
};

/* FUN_00778370: slot 6 of the vtable at 0x16acfd0: after the body's reset,
 * flags and the object at +0x70 set, the direction at +0x100 set back to
 * (0, 1, 0, 0) and turned back by the argument's rotation; the rotation from
 * the direction to the turned one, taken through the argument's rotation,
 * is the one at +0xc0, after the identity at +0xb0. Not in FUN_00774760's
 * file: that body reaches this one at the link only, so the four 1s at +0x44
 * are one vector store made among this function's own stores (0x778460) */
void FUN_00778370(Object00778370 *self, const Start00774760 *start) /* derived name */
{
    FUN_00774760(self, start);
    self->unknown24.unknown4 = 1;
    self->unknown24.unknownc = 1;
    self->unknown24.unknown14 = 1;
    self->unknown24.requested = 1;
    self->unknown24.unknown24 = 1;
    self->unknown24.unknown28 = 1;
    self->unknown24.unknown2c = 1;
    self->unknown70->unknownc8 = 0;
    self->unknown70->unknown0 = 0.4f;
    self->unknown70->unknown4[0] = 0.01f;
    self->unknown70->unknown4[1] = 0.4f;
    const int first = self->unknown68->unknownb08; /* derived name */
    self->unknown68->unknownc00->setUnknown60(first);
    const int second = self->unknown68->unknownb0c; /* derived name */
    self->unknown68->unknownc00->setUnknown64(second);
    self->unknown100 = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    const Quaternion &rotation = start->rotationd0;
    const Float4A local =
        FUN_01343bb0(Float4A(0.0f, 1.0f, 0.0f, 0.0f), Float4A(-rotation.xyzw.x, -rotation.xyzw.y,
                                                              -rotation.xyzw.z, rotation.xyzw.w));
    const Quaternion turn(Object0020d4b0(0.0f, 1.0f, 0.0f, local.x, local.y, local.z).rotation);
    Quaternion turned;
    FUN_013439c0(&turned.xyzw, &rotation.xyzw, &turn.xyzw);
    self->unknownb0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion result, relative;
    const Quaternion inverse(-turned.xyzw.x, -turned.xyzw.y, -turned.xyzw.z, turned.xyzw.w);
    FUN_013439c0(&relative.xyzw, &inverse.xyzw, &rotation.xyzw);
    const Float4A &identity = self->unknownb0;
    const Quaternion identityBack(-identity.x, -identity.y, -identity.z, identity.w);
    FUN_013439c0(&result.xyzw, &relative.xyzw, &identityBack.xyzw);
    self->unknownc0 = result.xyzw;
}
