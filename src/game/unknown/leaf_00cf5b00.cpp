/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_renderable008f3650.h"

/* derived name: the next component of the type from `next` on, `next` left
 * after it (the node's own nextComponent without the reader lock) */
static Object01343880 *nextOfType(Object016b85e0 *node, const Type00503fb0 *type,
                                  unsigned &next) /* derived name */
{
    Object01343880 *found = 0;
    for (unsigned i = next; i < node->components.size(); ++i) {
        if (::isKindOf(node->componentAt(i)->type, type)) {
            found = node->componentAt(i);
            next = i + 1;
            break;
        }
    }
    return found;
}

/* derived name: every renderable among the node's components and its
 * descendants' takes the flag bit 17 of its flags holds (its +0x40 set to 1
 * where it is 0) */
void FUN_00cf5b00(Object016b85e0 *node, const int &enabled) /* derived name */
{
    const Type00503fb0 *type = D_5948180;
    unsigned next = 0;
    for (Object01343880 *found = nextOfType(node, type, next); found;
         found = nextOfType(node, type, next)) {
        Renderable008f3650 *component = static_cast<Renderable008f3650 *>(found);
        component->setRenderableFlag(0x20000, enabled);
        if (component->unknown40 == 0)
            component->unknown40 = 1;
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00cf5b00(node->childAt(i), enabled);
}
