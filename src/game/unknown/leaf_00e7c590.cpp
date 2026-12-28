/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d16a0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_renderable008f3650.h"
#include "tlg_hks.h"

/* derived names: the types asked for; not traced */
extern Type00503fb0 *D_5939080; /* the entity's */
extern Type00503fb0 *D_5948f08; /* a shape component's: an entity with one gets none */
/* D_5948180: the child's component the shape takes (tlg_game_renderable008f3650.h) */
extern Type00503fb0 *D_5946d30; /* the shape's */

/* derived names: the shape made, the component held at +0xd0 */
class Shape00e7c590 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xac];
    AtomicRef0045c470<Object01343880> componentd0; /* +0xd0 */
};

/* FUN_00e7c590: the script function "CreatePhysicsShapeFromEntity"
 * (FUN_00e7ca40 registers it): with an argument, the entity it names (of
 * D_5939080's type) with no component of D_5948f08's type and at most one
 * child of D_59453d0's type: the first such child whose component of
 * D_5948180's type has 1 or less at +0x34 gets a new shape of D_5946d30's
 * type made holding that component, pushed; 1 result, else 0. derived name */
// NONMATCHING: 852 bytes for 845: the base drops the first lookup's count once (0xe7c688), here the drop is copied
// into both ways out of the search; the base keeps the stack guard's address in r15 from 0xe7c5a1 on
int FUN_00e7c590(lua_State *state)
{
    if (argumentCount(state) > 0) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        if (object && object->isKindOf(D_5939080)) {
            Object016b85e0 *entity = static_cast<Object016b85e0 *>(object);
            if (!entity->findComponent(D_5948f08)) {
                unsigned counted = 0;
                for (unsigned i = 0; i < entity->children.size(); ++i)
                    counted += ::isKindOf(entity->childAt(i)->type, D_59453d0);
                if (counted <= 1) {
                    for (unsigned i = 0; i < entity->children.size(); ++i) {
                        Object016b85e0 *child = entity->childAt(i);
                        if (!::isKindOf(child->type, D_59453d0))
                            continue;
                        Renderable008f3650 *component =
                            static_cast<Renderable008f3650 *>(child->component(D_5948180));
                        if (component && component->unknown34 <= 1) {
                            Shape00e7c590 *shape = static_cast<Shape00e7c590 *>(
                                FUN_00cbc5a0(D_5945a38, D_5946d30, Name(), 0));
                            shape->componentd0.set(component);
                            FUN_00c89360(state, shape);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
