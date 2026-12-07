/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_component00469b70.h"
#include "tlg_game_findnode.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern Name D_57d5834;          /* derived name: the condor's node holding the points */
extern Name D_57d54f0[8];       /* derived name: the names of the condor's eight points */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived name: the node a name names, when this thread may use it and it is
 * a node of the type D_5939080 points to (or one derived from it), else null */
static inline Object016b85e0 *nodeNamed(const Name &name)
{
    Object016b9108 *object = usableNamed(name);
    return object && object->isKindOf(D_5939080) ? static_cast<Object016b85e0 *>(object) : 0;
}

/* derived names: a script C function: for the node its first argument holds
 * and that node's component of the type D_57d4a68 points to, the nearest of
 * the eight points (D_57d54f0, looked up under the node) to the node
 * D_57d5834 names under the node named "Condor" is stored in the component
 * (+0xa5c, -1 for none) and the component marked (+0x484); returns 0 (no
 * results). */
int FUN_0046eed0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Component00469b70 *component = static_cast<Component00469b70 *>(node->findComponent(D_57d4a68));
    if (!component)
        return 0;
    Object016b85e0 *condor = nodeNamed(Name("Condor"));
    if (!condor)
        return 0;
    Object016b85e0 *centre = findNode(D_57d5834, condor);
    if (!centre)
        return 0;
    int nearest = -1;
    float best = HUGE_VALF;
    for (int i = 0; i < 8; ++i) {
        Object016b85e0 *point = findNode(D_57d54f0[i], node);
        if (!point)
            continue;
        const float dx = centre->unknown120.x - point->unknown120.x;
        const float dy = centre->unknown120.y - point->unknown120.y;
        const float dz = centre->unknown120.z - point->unknown120.z;
        const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance < best) {
            best = distance;
            nearest = i;
        }
    }
    component->nearestPoint = nearest;
    component->pointChosen = true;
    return 0;
}
