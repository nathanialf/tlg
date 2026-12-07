/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the object at +0x138 of FUN_003336f0's argument (its one
 * caller FUN_003bb130): a component at +0x28 and the name of a node at
 * +0xd8 */
struct Source003336f0 { /* derived name */
    u8 unknown0[0x28];
    Component00503fb0 *component; /* +0x28 */
    u8 unknown30[0xa8];
    Name nodeName; /* +0xd8 */
};

struct Holder003336f0 { /* derived name */
    u8 unknown0[0x138];
    Source003336f0 *source; /* +0x138 */
};

/* derived names: an object of the type D_57ce900 points to: an int at
 * +0x2ac (not traced) */
class Target003336f0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x288];
    int value2ac; /* +0x2ac */
};

extern Type00503fb0 *D_5939080;  /* derived name: the node's type */
extern Type00503fb0 *D_581b510;  /* derived name: the components' type */
extern Type00503fb0 *D_57ce900;  /* derived name: the target's type */
extern const char D_1565ef5[10]; /* derived name: the component's name */

/* derived names: the node the source's name at +0xd8 names (of the type
 * D_5939080 points to), else the node of the source's component; among its
 * components of the type D_581b510 points to the first whose name at +0x54
 * is the string at 0x1565ef5's (a local static): the object its second name
 * at +0x58 names (of the type D_57ce900 points to) is stored through `out`
 * when that is given and its int at +0x2ac returned; 0 when any is missing */
int FUN_003336f0(const Holder003336f0 *holder, Target003336f0 **out) /* derived name */
{
    static Name D_57ce058(D_1565ef5, false);
    const Source003336f0 *source = holder->source;
    Component00503fb0 *component = source->component;
    if (!component)
        return 0;
    Object016b85e0 *node = findNamed<Object016b85e0>(source->nodeName, D_5939080);
    if (!node)
        node = component->node;
    if (!node)
        return 0;
    unsigned next = 0;
    while (Component00503fb0 *component = node->findComponent(D_581b510, next)) {
        GameObjectExt *found = static_cast<GameObjectExt *>(component);
        if (found->name == D_57ce058) {
            Target003336f0 *target = findNamed<Target003336f0>(found->name58, D_57ce900);
            if (!target)
                return 0;
            const int value = target->value2ac;
            if (out)
                *out = target;
            return value;
        }
    }
    return 0;
}
