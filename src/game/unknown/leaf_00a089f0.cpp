/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_relocater00a089f0.h"

/* derived names: the script C function "RBRelocater_Prepare" ("rigid
 * bodies Prepare in RBRelocateExt."; FUN_00a07af0's registration, lea at
 * 0xa07b4b), of the reader leaf_007d8be0.cpp's functions use: reads its first argument as an object through
 * FUN_00c8c290 and, when it is of the type D_5833b28 points to (or one
 * derived from it), takes the node at +0x28: with a node, its slot 7 is
 * called and its rows at +0x140 and +0x120 copied to +0x60 and +0x70, and
 * the int at +0x80 set to 1; with none the int is 0. Returns 0 (no
 * results). The C function's own name is unknown. */
extern Type00503fb0 *D_5833b28; /* derived name: the object's type */
extern Type00503fb0 *D_5946a58; /* derived name: the type of RigidBodyExt */

/* the object when it is a relocater (its type D_5833b28 or one derived from it), else null: the
 * answer is a choice of the pointer handed in, made before the function is held in line
 * (cookbook 16862) */
static inline Relocater00a089f0 *castRelocater(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0;
}

/* derived names: the script C function "RBRelocater_Regist" ("regist rigid
 * body."; FUN_00a07af0's registration): reads its first two arguments as
 * objects through FUN_00c8c290 and, when the first is a relocater and the
 * second of the type D_5946a58 points to, adds the second to the
 * relocater's bodies unless it is there, as FUN_007267f0 enters a body in
 * the snooper's array: one counted reference holds it over the search and
 * the append (its null test is the release's too: found 0, not found 1 in
 * r12b at 0xa0859e and 0xa08581), both of which take the pointer. The
 * array's address is worked out between the cast and the reference
 * (0xa0857d, 0xa08591). Returns 0 (no results). */
int FUN_00a08420(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *body = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &body);
    if (object && body && isA(object, D_5833b28) && isA(body, D_5946a58)) {
        Relocater00a089f0 *relocater = castRelocater(object);
        RigidBodyExt *rigidBody = static_cast<RigidBodyExt *>(kindOfInLine(body, D_5946a58));
        Array01343a80<AtomicRef0045c470<RigidBodyExt>> &bodies = relocater->bodies;
        const AtomicRef0045c470<RigidBodyExt> held(rigidBody);
        if (!bodies.contains(rigidBody))
            new (bodies.append()) AtomicRef0045c470<RigidBodyExt>(rigidBody);
    }
    return 0;
}

/* derived names: the script C function "RBRelocater_Unregist" ("unregist
 * rigid body."; FUN_00a07af0's registration): the same two arguments and
 * tests, the second taken out of the relocater's bodies where it is there
 * (indexOf with a temporary counted reference, then removeAt; cookbook
 * 5896). The body's cast walks its types in line (0xa0883f to 0xa0885b): a
 * match of its own type and one of a parent both raise the count with no
 * null test (0xa08861). Returns 0. */
int FUN_00a08700(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *body = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &body);
    if (object && body && isA(object, D_5833b28) && isA(body, D_5946a58)) {
        Relocater00a089f0 *relocater = castRelocater(object);
        const int index = relocater->bodies.indexOf(AtomicRef0045c470<RigidBodyExt>(
            static_cast<RigidBodyExt *>(kindOfInLine(body, D_5946a58))));
        if (index != -1)
            relocater->bodies.removeAt(index);
    }
    return 0;
}

int FUN_00a089f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state);
    if (object && isA(object, D_5833b28)) {
        Relocater00a089f0 *relocater =
            isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0;
        int taken = 0;
        if (Object016b85e0 *node = relocater->node) {
            node->FUN_00c59010();
            relocater->unknown60 = node->unknown140.xyzw;
            relocater->unknown70 = node->unknown120;
            taken = 1;
        }
        relocater->unknown80 = taken;
    }
    return 0;
}

void FUN_00b48a80(Relocater00a089f0 *relocater); /* derived name */

/* derived names: the script C function "RBRelocater_Do" (FUN_00a07af0's
 * registration): reads its first argument as an object through
 * FUN_00c8c290 and, when it is a relocater, hands it to FUN_00b48a80, the
 * call RBRelocater_AllDo makes for each relocater (leaf_00a08c80.cpp).
 * Returns 0 (no results). The kind is tested twice, by the test and by the
 * cast; the link inlines both walks of the parents (derivesFrom). */
int FUN_00a08af0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state);
    if (object && isA(object, D_5833b28))
        FUN_00b48a80(isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0);
    return 0;
}
