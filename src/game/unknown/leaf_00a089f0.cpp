/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "RBRelocater_Prepare" ("rigid
 * bodies Prepare in RBRelocateExt."; FUN_00a07af0's registration, lea at
 * 0xa07b4b), of the reader leaf_007d8be0.cpp's functions use: reads its first argument as an object through
 * FUN_00c8c290 and, when it is of the type D_5833b28 points to (or one
 * derived from it), takes the node at +0x28: with a node, its slot 7 is
 * called and its rows at +0x140 and +0x120 copied to +0x60 and +0x70, and
 * the int at +0x80 set to 1; with none the int is 0. Returns 0 (no
 * results). The C function's own name is unknown. */
/* derived names: the relocater: the node at +0x28, two rows taken from it
 * and whether they were */
class Relocater00a089f0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x18];
    Array05943280<Ref00503fb0<Component00503fb0>> bodies; /* +0x48: the rigid bodies registered */
    Float4A unknown60;                                    /* +0x60 */
    Float4A unknown70;                                    /* +0x70 */
    int unknown80;                                        /* +0x80 */
};

extern Type00503fb0 *D_5833b28; /* derived name: the object's type */
extern Type00503fb0 *D_5946a58; /* derived name: the rigid body's type */

/* the object when it is a relocater (its type D_5833b28 or one derived from it), else null: the
 * answer is a choice of the pointer handed in, made before the function is held in line
 * (cookbook 16862) */
static inline Relocater00a089f0 *castRelocater(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0;
}

/* the object when it is a rigid body (its type D_5946a58 or one derived from it), else null
 * (cookbook 16862) */
static inline Component00503fb0 *castBody(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5946a58) ? static_cast<Component00503fb0 *>(object) : 0;
}

/* derived names: the script C function "RBRelocater_Regist" ("regist rigid
 * body."; FUN_00a07af0's registration): reads its first two arguments as
 * objects through FUN_00c8c290 and, when the first is a relocater and the
 * second of the type D_5946a58 points to, adds the second to the
 * relocater's bodies unless it is there (addUnique, a temporary counted
 * reference). Returns 0 (no results). */
// NONMATCHING: 75/201, 723 bytes as the base in a module probe with func_00503fb0.cpp and
// func_00c14bc0.cpp (round 1587B: the relocater's cast its own inline function, cookbook 16862: the
// walk's flag and `cmovne` are the base's, the frame and the first 36 instructions too; before it
// 27/200 at 720 bytes; round 1590B: the body's cast its own function called as `body ? castBody(body)
// : 0`, 68/204 before). Left: the body's cast is a pointer phi null-tested after its walk
// (`mov r13, r8; test r8, r8`) where the base threads the walk's two ends (found: the count raised,
// r12b 0; not found: r13 0, r12b 1), and the relocater and body registers (r15/r8 for r8/r13).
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
        relocater->bodies.addUnique(Ref00503fb0<Component00503fb0>(body ? castBody(body) : 0));
    }
    return 0;
}

/* derived names: the script C function "RBRelocater_Unregist" ("unregist
 * rigid body."; FUN_00a07af0's registration): the same two arguments and
 * tests, the second taken out of the relocater's bodies where it is there
 * (indexOf with a temporary counted reference, then removeAt; cookbook
 * 5896). Returns 0. */
// NONMATCHING: FUN_00a08420's residual (the relocater's cast a pointer phi, not the base's bool
// and cmov), 57/205, 766 bytes for 752 in the same probe; castRelocater here gave 50/209, 767
// bytes (round 1587B, one compile).
int FUN_00a08700(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *body = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&second, &body);
    if (object && body && isA(object, D_5833b28) && isA(body, D_5946a58)) {
        Relocater00a089f0 *relocater =
            isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0;
        const int index = relocater->bodies.indexOf(Ref00503fb0<Component00503fb0>(
            isA(body, D_5946a58) ? static_cast<Component00503fb0 *>(body) : 0));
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
            relocater->unknown60 = node->unknown140;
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
