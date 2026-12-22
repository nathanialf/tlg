/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5938140; /* derived name: the type of the objects a behaviour runs on */
extern Type00503fb0 *D_59381a8; /* derived name: the behaviours' type */

/* derived names: an entry of a behaviour's table of instances: the name
 * of the object it runs on, the instance's place in the behaviour's array
 * (-1 for none) and the next entry of the bucket */
struct InstanceEntry00c8b730 { /* derived name */
    unsigned name;             /* +0x0 */
    u8 unknown4[0x4];
    int index;                   /* +0x8 */
    InstanceEntry00c8b730 *next; /* +0x10 */
};

/* derived names: a behaviour as far as its instances (the array at +0x28)
 * and their table by the object's name (256 buckets from +0x40, the name's
 * low byte) */
struct Behaviour00c8b730 : Object016b9108 { /* derived name */
    Object016b9108 **instances;             /* +0x28 */
    u8 unknown30[0x10];
    InstanceEntry00c8b730 *buckets[256]; /* +0x40 */

    /* the instance for the object of a name, null for none */
    Object016b9108 *instance(const Name &name) const /* derived name */
    {
        for (InstanceEntry00c8b730 *entry = buckets[name.index & 0xff]; entry; entry = entry->next)
            if (entry->name == name.index)
                return entry->index >= 0 ? instances[entry->index] : 0;
        return 0;
    }
};

/* derived names: the script C function "BhvGetNodeInstance" (FUN_00c83870's
 * registration names it, lea at 0xc84c71; its C name is unknown): with two
 * arguments or more, the first an object of the type at 0x5938140 (or one
 * derived from it) and the second the name of a behaviour (a string or a
 * number), the behaviour's instance for the object is pushed (one result);
 * no result otherwise. */
// NONMATCHING: 517 bytes as the base in a mini with func_00503fb0.cpp and func_00cbb000.cpp (round 2206E,
// 2 compiles): every instruction, register and block the base's but two things: the name's hashed string
// has a slot of its own in the base ([rbp-0x68], 0xc8b7f5; the frame 0x58), here the reader's ([rbp-0x50]),
// given back when objectArgument() ends; and the result's zero is made again after the reader's call.
// Reading: the string is a local of this function, not of nameArgument() (not compiled)
int FUN_00c8b730(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 0;
    Object016b9108 *object = objectArgument(state);
    if (!object || !object->isKindOf(D_5938140))
        return 0;
    const HksObject *value = state->base + 1;
    if (!(value < state->top) || ((value->type & 0xf) != 3 && (value->type & 0xf) != 4))
        return 0;
    Name name = nameArgument(state, 2);
    if (!name.index)
        return 0;
    Behaviour00c8b730 *behaviour = static_cast<Behaviour00c8b730 *>(D_17ac870[name.index].record18);
    if (behaviour && ((behaviour->flags16 & 4) || threadMayUse()) &&
        behaviour->isKindOf(D_59381a8)) {
        if (Object016b9108 *instance = behaviour->instance(object->name)) {
            FUN_00c89360(state, instance);
            return 1;
        }
    }
    return 0;
}
