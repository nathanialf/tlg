/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c3380.h"
#include "tlg_game_object016c33b8.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: the pair of tables of Object016c3380 (the first, the type its
 * creator FUN_012b4050 takes) and of the class below (the second, FUN_012b4700's) */
extern Tables00c1ac70 D_5ad9230;

/* derived name: the complete destructor: every object of Object016c3380's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016c33b8::~Object016c33b8()
{
    Type00503fb0 *registry = D_5ad9230.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c3380 *object = static_cast<Object016c3380 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}

/* derived names: slot 5 (FUN_012b4950): the context is given the holder at
 * +0x28 and its node's component of the type at 0x57fd340; the objects of
 * the arrays at +0x48 and +0x60 (mode 2) or at +0x78 run with it, the pass
 * set to the array's number before each array that holds any; then the
 * pass is -1 and the pair cleared (one 16-byte store). */
// The pair's address (`lea r15, [ctx+0x668]`) stays above the reader's drop and the store at +0x670 by
// the scheduler rule for a locked decrement
// (tools/patches/llvm-3.7.1-lockdec-01-locked-dec-one-micro-op.patch and lockdec-02, D97).
void Object016c33b8::slot5(Context016b4560 *context)
{
    context->group668 = owner28;
    context->component670 = context->node->component(D_57fd340);
    if (context->mode4 == 2) {
        runAll(refs48, context, 0);
        runAll(refs60, context, 1);
    } else {
        runAll(refs78, context, 2);
    }
    context->pass678 = -1;
    context->group668 = 0;
    context->component670 = 0;
}
