/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component00469b70.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * tlg_game_command003e4440.h's), its index the argument's offset from the
 * first less the count of arguments */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int argument)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: the game object (0x5938c40) as far as this function reads
 * it: the node at +0x108 (leaf_001b4b30.cpp's) */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x108];
    Object016b85e0 *unknown108; /* +0x108 */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68;       /* derived name: the soldier component's type */
extern Type00503fb0 *D_581b510;       /* derived name: the holder component's type */
extern Name D_57d6b8c;                /* derived name (leaf_004899a0.cpp) */
extern const Type00503fb0 *D_57d6660; /* derived name: the parent's type */
extern int D_5945a14;                 /* derived name: a counter of the objects made */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived name: the node an argument of the frame holds (counted from 0),
 * else null; the type read after the reader's call */
static inline Object016b85e0 *nodeAt(lua_State *state, int argument)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return static_cast<Object016b85e0 *>(object && object->isKindOf(D_5939080) ? object : 0);
}

/* the script C function "Soldier_SetInitialWeapon" (FUN_002212a0 registers
 * it): the first argument a node with a soldier component, the second the
 * weapon's node. A copy of the weapon is made (none for a type with flag 2
 * at +0x2c), marked 0x800 unless the soldier's record is of kind 10, put
 * under the node of the component of the type D_581b510 points to that the
 * soldier's name at +0xa78 names, or else under the object the Name at
 * 0x57d6b8c names (of the type D_57d6660 points to), or else under the game
 * object's node, and handed to the soldier (FUN_0045c470). Pushes the copy
 * (null when none was made); one result. */
// NONMATCHING: in a mini with func_00503fb0.cpp and func_00cbb000.cpp 794 bytes for 796, every
// block the base's in its order: the base keeps the stack guard's address in r13 from the entry and
// loads it again where r13 served another value (0x467da9, 0x467ed8), the first node in rbx and the
// pushed object in rsi; this build loads the guard's address at the end alone (cookbook 16463, the
// open region-wide class). 3 compiles.
int FUN_00467c20(lua_State *state) /* derived name */
{
    Object016b85e0 *node = nodeAt(state, 0);
    Object016b85e0 *weapon = nodeAt(state, 1);
    Object016b85e0 *copy = 0;
    if (node && weapon) {
        Component00469b70 *soldier = static_cast<Component00469b70 *>(node->component(D_57d4a68));
        if (soldier && !(weapon->type->flags & 2)) {
            copy = static_cast<Object016b85e0 *>(
                FUN_00cb8ac0(weapon->type, 1, weapon, __sync_add_and_fetch(&D_5945a14, 1)));
            if (copy) {
                Object016b85e0 *parent = 0;
                if (soldier->unknown390->kind != 10) {
                    if (Object016b9108 *named = usableNamed(soldier->holderName))
                        if (Object016b9108 *holder = kindOf(named, D_581b510))
                            parent = static_cast<Component00503fb0 *>(holder)->node;
                    copy->unknown24 |= 0x800;
                }
                if (!parent)
                    parent = findNamedOf<Object016b85e0>(D_57d6b8c, D_57d6660);
                if (!parent)
                    parent = D_5938c40->unknown108;
                FUN_00c55dd0(copy, parent, 0);
                FUN_0045c470(soldier,
                             static_cast<Value0045c470 *>(static_cast<Object016b9108 *>(copy)));
            }
        }
    }
    FUN_00c89360(state, copy);
    return 1;
}
