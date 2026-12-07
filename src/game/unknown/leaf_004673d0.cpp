/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b3a88.h"
#include "tlg_hks.h"

/* the emptying of the arrays of counted references is compiled once, in
 * leaf_0134f620.cpp, and called here (`call 0x138c8d0`) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

extern Type00503fb0 *D_57d4a68; /* derived name: the soldier component's type */
extern Type00503fb0 *D_59459e8; /* derived name: the type of the entity's target */

/* derived name: the soldier component, as far as its volume entity at
 * +0xd68 */
struct Component004673d0 : Component00503fb0 {       /* derived name */
    u8 unknown8c[0xd68 - sizeof(Component00503fb0)]; /* not traced */
    Object016b3a88 *volume;                          /* +0xd68 */
};

/* derived name: the object an argument of the frame holds when it is of the
 * type (or one derived from it), else null; the type variable taken by
 * reference and read after the argument (`mov rcx, [D_57d4a68]` at 0x467438,
 * after the reader's call), as tlg_game_command003e4440.h's */
static inline Object016b9108 *objectArgument(lua_State *state, int argument,
                                             Type00503fb0 *const &type)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return object && object->isKindOf(type) ? object : 0;
}

/* the script C function "Soldier_SetupVolumeEntity" (FUN_002212a0 registers
 * it): the first argument a soldier component, the second an object of the
 * type D_59459e8 points to or not; the volume entity under the component's
 * node, when it has one, is emptied and taken out, and a new one made from
 * the registry under the empty name, put under the node, kept at +0xd68,
 * given the target, reset (FUN_00ad77d0) and handed 8 (FUN_00ad78e0).
 * Returns 0. */
int FUN_004673d0(lua_State *state) /* derived name */
{
    Component004673d0 *soldier =
        static_cast<Component004673d0 *>(objectArgument(state, 0, D_57d4a68));
    Object016b9108 *target = objectArgument(state, 1, D_59459e8);
    if (soldier && soldier->node) {
        Object016b85e0 *node = soldier->node;
        if (Object016b3a88 *old = static_cast<Object016b3a88 *>(FUN_00c57870(node, D_582d0d8, 0))) {
            old->emptyEntries();
            FUN_00c57220(old);
        }
        Object016b3a88 *entity = Object016b3a88::make();
        FUN_00c55dd0(entity, node, 0);
        soldier->volume = entity;
        if (target)
            entity->FUN_00ad6d20(target);
        entity->FUN_00ad77d0();
        entity->FUN_00ad78e0(8);
    }
    return 0;
}
