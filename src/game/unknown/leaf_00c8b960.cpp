/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * tlg_game_command003e4440.h's, which this unit cannot include with the
 * world's lock: the two headers type D_5938c40 apart) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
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

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5949560; /* derived name: the occluder's type */

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: an occluder made under a name (mode 0); the type is read
 * after the name is made (as leaf_00f8c790.cpp's makeTarget: the owner,
 * read first, is shared by the two calls below, the type is read in each) */
static inline Object016b9108 *makeOccluder(Object05945a38 *objects, const Name &name)
{
    return FUN_00cbc5a0(objects, D_5949560, name, 0);
}

/* derived names: the script C function "AddSphereOccluderExt" (FUN_00c83870's
 * registration names it, lea at 0xc8578a; its C name is unknown): the first
 * argument names a node of D_5939080's type, the second (when given) the
 * occluder; a node with no component of D_5949560's type is given one, made
 * under the second name (the empty name without it) and added as a child
 * under the world's write lock. No result. */
// NONMATCHING: module-only (the kind walks, the write lock and FUN_00cbc5a0 are the link's): in a mini
// module (this unit, func_00503fb0.cpp, func_00d8f040.cpp, leaf_00cbc5a0.cpp) 718 bytes for 718, the
// one difference the empty name's arm: the base stores the temporary's 0 before `lea rdx, [rbp-0x80]`,
// the build after it. Single-unit 690 (the walks and the lock are calls there).
// Round 1656E (the mini's machine dumps, no source compile): the arm reaches the post-RA scheduler as
// [store 0; load type; lea] (the IR's order) and leaves it as [load; lea; store]: the lea has height 1
// (rdx is live into the shared tail), the store 0. The base's [load; store; lea] needs the store to
// have a successor in its region (a later access of the temporary before the call) or the lea none.
int FUN_00c8b960(lua_State *state)
{
    Name name;
    Name occluderName;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    if (argumentCount(state) >= 2) {
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c91140(&second, &occluderName);
    }
    Object016b85e0 *node = findNamed<Object016b85e0>(name, D_5939080);
    if (node && !node->findComponent(D_5949560)) {
        Object016b9108 *occluder;
        if (occluderName.index)
            occluder = makeOccluder(D_5945a38, occluderName);
        else
            occluder = makeOccluder(D_5945a38, Name());
        WorldWriteLock05938c40 lock;
        node->addChild(occluder);
    }
    return 0;
}
