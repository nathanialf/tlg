/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_idholder00abbfd0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

/* derived names throughout: FUN_00abb6d0, called by slot 7 of the classes
 * at 0x16a9518 and 0x16a9638 (0x3f1ae5, 0x3f588f) with an owner, a node and
 * a holder (the object and the state of the argument it is given,
 * Argument003f4010). When the node has a component of the type the pointer at
 * 0x5946a58 holds, the holder is marked (its int at +0x30 set to 1), the
 * component flagged (bit 28 of its word at +0x64, bit 2 of its flags with
 * it), and the holder's names become those of the nodes FUN_0075f7e0 finds
 * from the node under the owner's two names that have such a component
 * too, each of those components flagged the same way. None of the three
 * classes is traced further. */
extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived name: the nodes found from `node` under the names */
void FUN_0075f7e0(Object016b85e0 *node, const Array01343a80<Name> &names,
                  Array01343a80<Object016b85e0 *> &found);

/* bit 28 of the component's word at +0x64 set where it is not, bit 2 of
 * its flags with it (`or ecx, 0x10000000; cmp edx, ecx; je`) */
static inline void flag(RigidBodyExt *component) /* derived name */
{
    const unsigned flags = component->nonContactGroup | 0x10000000;
    if (component->nonContactGroup != flags) {
        component->nonContactGroup = flags;
        component->flags |= 4;
    }
}

// NONMATCHING: whole module 219/348, 1290 bytes as the base, equal through the holder's names
// emptied; left: the loop over the found nodes, where the base keeps the found count in a slot
// read again only after a component is flagged and the block read once a pass (the element read
// again after the drop), and the build reads the count at each latch. It turns on what the
// module knows of FUN_0075f7e0 (not written): a probe defining it with `found` nocapture gave
// the cached count but no read after the flag and the block hoisted (round 801D); the callee's
// own body is the next lead.
void FUN_00abb6d0(Object003319f0 *owner, Object016b85e0 *node, State003f4010 *holder)
{
    RigidBodyExt *component = static_cast<RigidBodyExt *>(node->component(D_5946a58));
    if (!component)
        return;
    holder->marked = 1;
    flag(component);

    Array01343a80<Name> names(2);
    names.push(owner->name620);
    names.push(owner->name624);
    Array01343a80<Object016b85e0 *> found;
    FUN_0075f7e0(node, names, found);

    holder->names.removeAll();
    for (unsigned i = 0; i < found.size(); ++i) {
        if (RigidBodyExt *other = static_cast<RigidBodyExt *>(found.at(i)->component(D_5946a58))) {
            holder->names.add(found.at(i)->name);
            flag(other);
        }
    }
}
