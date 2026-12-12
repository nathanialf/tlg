/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9638.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

void FUN_0134b900(Quaternion *out, float degrees); /* derived name; leaf_0134b900.cpp */

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived names: the objects slot 9 is handed, each read once: a rotation
 * at +0x140 of the first, a Name at +0x5b0 of the second, an angle at
 * +0x3160 of the third and one at +0x38 of the sixth. Not traced beyond the
 * reads. */
struct Owner003f60c0 { /* derived name */
    u8 padding0[0x140];
    Float4A rotation140; /* +0x140 */
};

struct Holder003f60c0 { /* derived name */
    u8 padding0[0x5b0];
    Name name5b0; /* +0x5b0 */
};

struct Angles003f60c0 { /* derived name */
    u8 padding0[0x3160];
    float angle3160; /* +0x3160 */
};

struct Angle003f60c0 { /* derived name */
    u8 padding0[0x38];
    float angle38; /* +0x38 */
};

struct Context003f60c0 {      /* derived name */
    Owner003f60c0 *owner0;    /* +0x0 */
    Holder003f60c0 *holder8;  /* +0x8 */
    Angles003f60c0 *angles10; /* +0x10 */
    u8 padding18[0x10];
    Angle003f60c0 *angle28; /* +0x28 */
};

/* the rotation about Y by an angle in degrees, copied lane by lane */
static inline Float4A rotationY(float degrees) /* derived name */
{
    Quaternion q;
    FUN_0134b900(&q, degrees);
    return Float4A(q.x, q.y, q.z, q.w);
}

/* NONMATCHING: 373 bytes for 447 in a mini with src/game/debug_draw.cpp (round 1802S, 4
 * compiles): with the turns and the found node handed to the debug draws (empty in the retail
 * build, tlg_game_debug_draw.h) the walk of the node's types is the base's (0x3f61f1 to
 * 0x3f625b). Left: the base calls FUN_0134b900 into a temporary and copies it into each turn
 * (`mov rax, [rbp-0x50]; mov [rbp-0x40], eax; shr rax, 0x20`: load, two stores, cookbook 23900),
 * frame 0xb8; here every call writes the turn itself (frame 0x98), 373 bytes for the
 * helper as written, its lanes assigned one by one, and the lanes assigned in place without it.
 * The unit-stage IR of the helper's lane form shows each copy as one <4 x i32> load and store,
 * which the link's MemCpyOpt (call slot) can fold into the call. Lead: a form
 * whose copy is not one whole-vector load and store at the unit stage (FUN_0134b900's own type,
 * 83 callers, a Float4A returned through the hidden pointer, not tried). Slot order in the base:
 * yaw, its temporary, left, temporary, right, temporary, turned, toLeft, base, toRight, base2. */
/* FUN_003f60c0: three turns of the owner's rotation made and the node the
 * holder's name gives looked up; nothing is kept (what used them is not in
 * this build) */
void Object016a9638::slot9(const Context003f60c0 *context)
{
    const Float4A &rotation = context->owner0->rotation140;
    const Name &name = context->holder8->name5b0;
    Float4A yaw = rotationY(context->angles10->angle3160);
    const Angle003f60c0 *angle = context->angle28;
    Float4A left = rotationY(angle->angle38);
    Float4A right = rotationY(-angle->angle38);
    Float4A turned;
    FUN_013439c0(&turned, &rotation, &yaw);
    Float4A base;
    FUN_013439c0(&base, &rotation, &yaw);
    Float4A toLeft;
    FUN_013439c0(&toLeft, &base, &left);
    Float4A base2;
    FUN_013439c0(&base2, &rotation, &yaw);
    Float4A toRight;
    FUN_013439c0(&toRight, &base2, &right);
    debugDrawVector(turned);
    debugDrawVector(toLeft);
    debugDrawVector(toRight);
    if (name.index != 0)
        debugDrawObject(findNamedInLine<Object016b9108>(name, D_5939080));
}
