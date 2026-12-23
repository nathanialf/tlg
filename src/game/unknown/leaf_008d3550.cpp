/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b0408.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: the RigidBodyExt of the node of the component a reference
 * of an impulse's record holds (its components walked under the node's
 * reader lock) */
static inline RigidBodyExt *rigidBodyOf(Object016b9108 *object)
{
    Object016b85e0 *node = static_cast<Object01343880 *>(object)->node;
    return static_cast<RigidBodyExt *>(node->component(D_5946a58));
}

/* derived name: an impulse's record copied into the MissionImpulse: the
 * attributes, the manifold's flag, the contacts (the four slots past the
 * count cleared) and the impulses. A function of its own: the arrays'
 * addresses stand above the count's test, one zero there for both loops
 * (0x8d36c5) and none before the copy loop (0x8d36dc), what the unit's
 * passes leave when they see the two loops a second time, in the caller */
static inline void copyRecord(Object016b0408 *impulse, const Entry016b02e0_b0 &entry)
{
    impulse->attributeA = entry.attributeA;
    impulse->attributeB = entry.attributeB;
    impulse->isNewManifold = entry.unknown20 == 0;
    impulse->numContacts = entry.numContacts;
    unsigned i;
    for (i = 0; i < impulse->numContacts; ++i) {
        const Contact016b02e0_b0 &contact = entry.contacts[i];
        impulse->contactPoints.at(i).x = contact.point[0];
        impulse->contactNormals.at(i).x = contact.normal[0];
        impulse->contactPoints.at(i).y = contact.point[1];
        impulse->contactNormals.at(i).y = contact.normal[1];
        impulse->contactPoints.at(i).z = contact.point[2];
        impulse->contactNormals.at(i).z = contact.normal[2];
        impulse->overlap.at(i) = contact.overlap;
    }
    for (; i < 4; ++i) {
        impulse->contactPoints.at(i).x = 0;
        impulse->contactNormals.at(i).x = 0;
        impulse->contactPoints.at(i).y = 0;
        impulse->contactNormals.at(i).y = 0;
        impulse->contactPoints.at(i).z = 0;
        impulse->contactNormals.at(i).z = 0;
        impulse->overlap.at(i) = 0;
    }
    for (int k = 0; k < 4; ++k)
        impulse->impulses.at(k) = entry.impulses[k];
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1ddd54) under the script name "GetImpulse" (its description
 * "GetImpulse(index)"): the impulse's record at the first argument's index
 * of the list D_581f4b8 holds copied into its MissionImpulse at +0xa8: the
 * two bodies' RigidBodyExts, and, when both are found, the attributes, the
 * manifold's flag, the contacts (the four slots past the count cleared) and
 * the impulses; pushes whether it was copied, returns 1. The C function's
 * own name is unknown. */
int FUN_008d3550(lua_State *state) /* derived name */
{
    const int index = toNumber(state, 1);
    Object016b02e0 *list = D_581f4b8;
    bool found = false;
    if (list->entriesb0.size() > (unsigned)index) {
        const Entry016b02e0_b0 &entry = list->entriesb0.at(index);
        Object016b0408 *impulse = list->impulse;
        impulse->rigidBodyA = rigidBodyOf(entry.pair8.first.get());
        impulse->rigidBodyB = rigidBodyOf(entry.pair8.second.get());
        if (impulse->rigidBodyA && impulse->rigidBodyB) {
            copyRecord(impulse, entry);
            found = true;
        }
    }
    pushBoolean(state, found);
    return 1;
}
