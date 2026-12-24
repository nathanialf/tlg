/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_findnode.h"
#include "tlg_game_object016a7650.h"

extern Type00503fb0 *D_59453d8; /* derived name: the Condor's type (tlg_game_joints0148a5e0.h) */
extern const Type00503fb0 *D_5948b00; /* derived name: the type of the nodes walked */
extern const Type00503fb0
    *D_5948f08; /* derived name: a shape component's type (leaf_00e7c590.cpp) */

/* derived names: slot 5 of the vtable at 0x16c6b68 (its pointer at
 * 0x16c6ba0), one of the vtables whose slot 0 is the destructor of
 * Object013a6a50 (FUN_013a6a50; leaf_01336680.cpp's FUN_01336680 is slot 5
 * of another). While the record of the game's tracking has no reference at
 * +0x10, the "Condor" is looked up and its nodes walked for one whose name
 * holds "condorA_model"; the first with a child "cdrA_skin_low" gives the
 * reference that child's first shape component (or none). Then, under the
 * tracking's lock, the components no one else holds (a count of 1) are
 * gathered last first and, when there are components at all, the record is
 * handed to the view in use; after the lock each gathered component is
 * taken out of the tracking (FUN_00830610). The object itself is not read. */
class Object013a6a50; /* derived name */

// NONMATCHING: 276/498 in a mini with leaf_01346b00.cpp and leaf_0139e0d0.cpp, 2059 bytes as the
// base's (round 1854D): the gather loop is the base's two loops now that the references' destructor
// is a call at the unit stage (the local array's destructor inlined there, its fields in SSA); left:
// register assignment from 0x1340827 (r12 / r15 / r13 in each other's places) and `xor esi, esi`
// where this build has `mov rsi, rbx` (0x1340ab4)
// Round 2118S: with findChild returning the child as the node it is (tlg_game_findnode.h's returns the root
// class) the component's search is the base's (`lock dec [rbx+0x30]`) and everything before 0x1340827 equal
void FUN_013403e0(Object013a6a50 *) /* derived name */
{
    Object016aec40 *tracking = D_57c9390->tracking();
    if (!tracking->record->held10.get()) {
        if (Object016b85e0 *condor =
                findNamedOf<Object016b85e0>(Name("Condor", false), D_59453d8)) {
            int cursor = 0;
            while (Object016b85e0 *node = FUN_00c57870(condor, D_5948b00, &cursor)) {
                if (!strstr(node->name.string(), "condorA_model"))
                    continue;
                if (Object016b9108 *skin = findChild(Name("cdrA_skin_low", false), node)) {
                    tracking->record->held10.set(
                        static_cast<Object016b85e0 *>(skin)->componentInLine(D_5948f08));
                    break;
                }
            }
        }
    }

    Array01343a80<AtomicRef0045c470<Object016b9108>> unused;
    tracking->lock.lock();
    if (unsigned count = tracking->components.size()) {
        for (int i = count; i-- > 0;) {
            if (tracking->components.at(i).get()->references != 1)
                continue;
            unused.pushOwned(tracking->components.at(i));
        }
        FUN_00c20c00(&D_57c9390->currentView()->holder31e30, tracking->record.get());
    }
    tracking->lock.unlock();
    for (AtomicRef0045c470<Object016b9108> component : unused)
        FUN_00830610(tracking, component.get());
}
