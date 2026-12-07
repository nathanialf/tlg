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
    Object016b85e0 *node = static_cast<Component00503fb0 *>(object)->node;
    return static_cast<RigidBodyExt *>(node->component(D_5946a58));
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1ddd54) under the script name "GetImpulse" (its description
 * "GetImpulse(index)"): the impulse's record at the first argument's index
 * of the list D_581f4b8 holds copied into its MissionImpulse at +0xa8: the
 * two bodies' RigidBodyExts, and, when both are found, the attributes, the
 * manifold's flag, the contacts (the four slots past the count cleared) and
 * the impulses; pushes whether it was copied, returns 1. The C function's
 * own name is unknown. */
// NONMATCHING: 76/190, 802 bytes = base (mini with func_00503fb0.cpp). The copy loop's
// preheader keeps the arrays' data addresses (LICM), so its index's zero is made
// there (`xor eax, eax`) where the base has one zero in the block before both
// loops; the offset reloaded into rdx and copied to r9 (base: r9), and the
// component walks' found/element in rsi (base: rdx). Measured (round 1623C): the unit's
// first LoopRotate (PassManagerBuilder.cpp:245) rotates the copy loop and LICM (246)
// hoists the three arrays' data-field GEPs into the new preheader (.lr.ph12), so ISel
// materializes the phi's zero there; CGP sinks the GEPs but runs
// EliminateMostlyEmptyBlocks first. The base's single zero reads as a preheader empty at
// CGP; hypothesis, not compiled: LICM's GEPs in the guard block (the first rotation
// refused, the late rotate at :327 rotating).
// A counter declared `unsigned i = 0;` before both loops: same bytes (same IR).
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
            found = true;
        }
    }
    pushBoolean(state, found);
    return 1;
}
