/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_57db090; /* derived name: the component's type */

/* derived names: the component of the type D_57db090 points to, as far as
 * its array of objects at +0x4808, each named at +0xc */
struct Component00416c70 : Component00503fb0 /* derived name */
{
    u8 unknown34[0x47d4];
    Array05943280<Object016b9108 *> objects; /* +0x4808 */
};

/* derived names: the object FUN_00416c70 fills, its list of names at +0x48 */
struct Object00416c70 /* derived name */
{
    u8 unknown0[0x48];
    Array05943280<Name> names; /* +0x48 */
};

/* derived name: the names of the objects the node's component of the type
 * D_57db090 points to holds, put in place of the object's names (nothing
 * done without a node or that component) */
void FUN_00416c70(Object00416c70 *self, Object016b85e0 *node) /* derived name */
{
    if (!node)
        return;
    Component00416c70 *component = static_cast<Component00416c70 *>(node->component(D_57db090));
    if (!component)
        return;
    self->names.removeAll();
    for (unsigned i = 0; i < component->objects.size(); ++i)
        self->names.add(component->objects.at(i)->name);
}
