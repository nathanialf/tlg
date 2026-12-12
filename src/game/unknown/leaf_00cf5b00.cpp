/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the components of the type the pointer at 0x5948180 holds
 * (Object016b9a30::slot8, leaf_013b3380.cpp, clears the same flag of the
 * first one: byte +0x3a bit 1), seen here as a 32-bit bit field at +0x38 */
extern Type00503fb0 *D_5948180;

class Component00cf5b00 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x38 - 0x24];
    unsigned unknown38 : 17; /* +0x38 bits 0-16 */
    unsigned enabled : 1;    /* +0x38 bit 17 */
    unsigned unknown38b : 14;
    u8 unknown3c[0x40 - 0x3c];
    int unknown40; /* +0x40: set to 1 where it is 0 */
};

struct Setting00cf5b00 { /* derived name */
    int enabled;         /* +0x0 */
};

/* derived name: the next component of the type from `next` on, `next` left
 * after it (the node's own nextComponent without the reader lock) */
static Object016b9108 *nextOfType(Object016b85e0 *node, const Type00503fb0 *type,
                                  unsigned &next) /* derived name */
{
    Object016b9108 *found = 0;
    for (unsigned i = next; i < node->components.size(); ++i) {
        if (::isKindOf(node->componentAt(i)->type, type)) {
            found = node->componentAt(i);
            next = i + 1;
            break;
        }
    }
    return found;
}

// NONMATCHING: 76/85 under the installed compiler and under selnull-01 alike (round 616E,
// its control: the walk's found pointer tested after the loop, no flag, as the base); left:
// the store of bit 17 at +0x38 (the base `mov edi, 0x20000; cmp [r14], 0; jne; xor edi,
// edi; or`, the build `setne; shl 17; or`)
/* derived name: every component of the type under the node and its
 * descendants takes the setting's flag (and its +0x40 set where 0) */
void FUN_00cf5b00(Object016b85e0 *node, const Setting00cf5b00 *setting) /* derived name */
{
    const Type00503fb0 *type = D_5948180;
    unsigned next = 0;
    for (Object016b9108 *found = nextOfType(node, type, next); found;
         found = nextOfType(node, type, next)) {
        Component00cf5b00 *component = static_cast<Component00cf5b00 *>(found);
        component->enabled = setting->enabled ? 1 : 0;
        if (component->unknown40 == 0)
            component->unknown40 = 1;
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00cf5b00(node->childAt(i), setting);
}
