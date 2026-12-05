/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

void FUN_00d4d100(Array05943280<Component00503fb0 *> *found,
                  Object016b85e0 *node); /* derived name */

/* derived names: a component of the type at 0x5948f08 (the ones
 * FUN_00d4d100 collects): a value at +0x19c */
struct Target00d41770 : public Component00503fb0 { /* derived name */
    u8 unknown8c[0x110];
    int unknown19c; /* +0x19c */
};

/* derived names: the counted object FUN_00d41770 is a method of: a node at
 * +0x28, a value at +0x34 and the components it gave the value to at +0x48 */
class Object00d41770 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x4];
    int value34; /* +0x34 */
    u8 unknown38[0x10];
    Array05943280<Component00503fb0 *> components; /* +0x48 */
};

/* derived names: with flag 2 at +0x16 and a node whose bit 0 at +0x24 is
 * set, the node's components of the type at 0x5948f08 collected when there
 * are none yet, else each given the value at +0x34; 1. No direct caller (a
 * slot). */
int FUN_00d41770(Object00d41770 *self) /* derived name */
{
    if ((self->flags16 & 2) && self->node && (self->node->unknown24 & 1)) {
        if (self->components.size() == 0) {
            FUN_00d4d100(&self->components, self->node);
        } else {
            for (unsigned i = 0; i < self->components.size(); ++i) {
                Target00d41770 *target = static_cast<Target00d41770 *>(self->components.at(i));
                target->unknown19c = self->value34;
            }
        }
    }
    return 1;
}
