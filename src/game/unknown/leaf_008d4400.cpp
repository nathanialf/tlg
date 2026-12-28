/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

void FUN_008e08e0(Object016b02e0 *list, const Name &name, Object016b02e0::Bodies *out);

/* derived name: the index of the first impulse between a body of one root and a body of the other, in
 * either order, -1 for none */
static inline int findImpulse(Object016b02e0 *list, const Name &rootA, const Name &rootB)
{
    Object016b02e0::Bodies bodiesA;
    FUN_008e08e0(list, rootA, &bodiesA);
    Object016b02e0::Bodies bodiesB;
    FUN_008e08e0(list, rootB, &bodiesB);
    for (unsigned i = 0; i < list->entriesb0.size(); ++i) {
        const Entry016b02e0_b0 &entry = list->entriesb0.at(i);
        Object016b9108 *first = entry.pair8.first.get();
        if (!static_cast<Object01343880 *>(first)->node)
            continue;
        Object016b9108 *second = entry.pair8.second.get();
        if (!static_cast<Object01343880 *>(second)->node)
            continue;
        for (unsigned j = 0; j < bodiesA.size(); ++j) {
            const Object016b9108 *body = bodiesA.at(j);
            if (first == body) {
                for (unsigned k = 0; k < bodiesB.size(); ++k)
                    if (second == bodiesB.at(k))
                        return i;
                break;
            }
            if (second == body) {
                for (unsigned k = 0; k < bodiesB.size(); ++k)
                    if (first == bodiesB.at(k))
                        return i;
                break;
            }
        }
    }
    return -1;
}

/* the script C function "GetImpulsePair" (FUN_001db8b0 registers it at 0x1dddc3): the index of the first
 * impulse between the two arguments roots; pushes it, returns 1. The C function own name is unknown */
// NONMATCHING: first text, 818 bytes for 1,194, 163 of 287 instructions aligned (round 2850S)
int FUN_008d4400(lua_State *state) /* derived name */
{
    Name rootA = Name(HashedString(state, 1));
    Name rootB = Name(HashedString(state, 2));
    pushInteger(state, findImpulse(D_581f4b8, rootA, rootB));
    return 1;
}
