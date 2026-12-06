/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the component of the type D_581b260 points to, as far as
 * this function reads it: the name of its target at +0x3c */
struct Component0048fea0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x18];
    Name target3c; /* +0x3c */
};

struct Object0045e2c0; /* leaf_0045e2c0.cpp */

extern Type00503fb0 *D_581b260; /* derived name: the component's type */
extern Type00503fb0 *D_5939080; /* derived name: the target's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the target's component's type */
extern const Name D_57d6b70;    /* derived name: the name of no target */

void FUN_0045e2c0(Float4 &position, const Object0045e2c0 *object); /* derived name */

/* derived names: the position (FUN_0045e2c0) of the component of the type
 * D_57d4a68 points to of the node named by the target name of the node's
 * component of the type D_581b260 points to (a node of the type D_5939080
 * points to, usable by this thread, the name not the one at 0x57d6b70);
 * zero when there is none. Written to the first argument. */
void FUN_0048fea0(Float4 &position, Object016b85e0 *node) /* derived name */
{
    if (node) {
        Component0048fea0 *component = static_cast<Component0048fea0 *>(
            static_cast<Object016b9108 *>(node->component(D_581b260)));
        if (component) {
            Object016b85e0 *target = findNamed<Object016b85e0>(component->target3c, D_5939080);
            if (target && !(component->target3c == D_57d6b70)) {
                if (Object016b9108 *found = target->findComponent(D_57d4a68)) {
                    FUN_0045e2c0(position, reinterpret_cast<const Object0045e2c0 *>(found));
                    return;
                }
            }
        }
    }
    position = Float4(0.0f, 0.0f, 0.0f, 0.0f);
}
