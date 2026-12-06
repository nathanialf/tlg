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
    u8 unknown30[0x30];
    Float4A unknown60; /* +0x60 */
    Float4A unknown70; /* +0x70 */
    int unknown80;     /* +0x80 */
};

extern Type00503fb0 *D_5833b28; /* derived name: the object's type */

/* the walk of a type's parents alone (func_00503fb0.cpp): whether one of them is `type` */
bool derivesFrom(const Type00503fb0 *t, const Type00503fb0 *type); /* derived name */

/* whether the object is of the type: the object's own type is compared in line and only its
 * parents are walked by the call the link inlines. Two tests of one object in a row then
 * share the compare at the unit stage: the second walk is entered at the parent load on the
 * first walk's match (0xa08b70) and skipped where the type itself matched (0xa08b81). */
static inline bool isA(const Object016b9108 *object, const Type00503fb0 *type) /* derived name */
{
    return object->type == type || derivesFrom(object->type, type);
}

/* the object the frame's first argument holds, read through FUN_00c8c290
 * (leaf_0046fb90.cpp's): the pointer is a value from here on */
static inline Object016b9108 *objectArgument(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    return object;
}

int FUN_00a089f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state);
    if (object && isA(object, D_5833b28)) {
        Relocater00a089f0 *relocater =
            isA(object, D_5833b28) ? static_cast<Relocater00a089f0 *>(object) : 0;
        int taken = 0;
        if (Object016b85e0 *node = relocater->node) {
            node->slot7();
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
