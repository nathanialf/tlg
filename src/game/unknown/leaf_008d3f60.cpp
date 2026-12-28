/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt registered type */
/* func_008e2bc0.cpp: "Static", "Dynamic", "Kinematic" and "Ragdoll" */
extern Name D_581f5e0;
extern Name D_581f5e4;
extern Name D_581f5e8;
extern Name D_581f5ec;

void FUN_008e08e0(Object016b02e0 *list, const Name &name, Object016b02e0::Bodies *out);

/* derived name: whether a body is of the motion a name gives (0 to 3 at +0xac), true for a name that is
 * none of the four (0x8d4136 to 0x8d4224, and again 0x8d41b6 to 0x8d423d) */
static inline int isOfMotion(const RigidBodyExt *body, const Name &motion)
{
    if (motion == D_581f5e0)
        return body->unknownac == 0;
    if (motion == D_581f5e4)
        return body->unknownac == 1;
    if (motion == D_581f5e8)
        return body->unknownac == 2;
    if (motion == D_581f5ec)
        return body->unknownac == 3;
    return 1;
}

/* derived name: the index of the first impulse one of whose bodies is of the root a name gives, -1 for
 * none; with a motion, that body node is asked for its RigidBodyExt. As the base has it, the motion
 * is compared where there is NO such component (`test rax, rax; jne` to the answer, 0x8d412d, 0x8d41ad) */
static inline int findImpulse(Object016b02e0 *list, const Name &root, const Name &motion)
{
    Object016b02e0::Bodies bodies;
    FUN_008e08e0(list, root, &bodies);
    for (unsigned i = 0; i < list->entriesb0.size(); ++i) {
        const Entry016b02e0_b0 &entry = list->entriesb0.at(i);
        Object016b9108 *first = entry.pair8.first.get();
        Object016b85e0 *firstNode = static_cast<Object01343880 *>(first)->node;
        if (!firstNode)
            continue;
        Object016b9108 *second = entry.pair8.second.get();
        Object016b85e0 *secondNode = static_cast<Object01343880 *>(second)->node;
        if (!secondNode)
            continue;
        int which = 0;
        for (unsigned j = 0; j < bodies.size(); ++j) {
            const Object016b9108 *body = bodies.at(j);
            if (first == body) {
                which = 1;
                break;
            }
            if (second == body) {
                which = 2;
                break;
            }
        }
        if (which == 0)
            continue;
        if (motion.index == 0)
            return i;
        if (which == 2) {
            const RigidBodyExt *body =
                static_cast<RigidBodyExt *>(secondNode->componentInLine(D_5946a58));
            if (!body && !isOfMotion(body, motion))
                continue;
        } else if (which == 1) {
            const RigidBodyExt *body =
                static_cast<RigidBodyExt *>(firstNode->componentInLine(D_5946a58));
            if (!body && !isOfMotion(body, motion))
                continue;
        }
        return i;
    }
    return -1;
}

/* the script C function "GetImpulseSingle" (FUN_001db8b0 registers it at 0x1ddd9e): the index of the
 * first impulse of the first argument root, of the second one motion; pushes it, returns 1. The C
 * function own name is unknown */
// NONMATCHING: first text, 986 bytes for 1,183, 209 of 299 instructions aligned (round 2850S)
int FUN_008d3f60(lua_State *state) /* derived name */
{
    Name root = Name(HashedString(state, 1));
    Name motion = Name(HashedString(state, 2));
    pushInteger(state, findImpulse(D_581f4b8, root, motion));
    return 1;
}
