/* src/include/tlg_game_object016c70d0.h: the counted object whose vtable is
 * at 0x16c70d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C70D0_H
#define TLG_GAME_OBJECT016C70D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00760920.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00217500.h"
#include "tlg_math.h"

/* derived names: a triangle of the object below, 0xb0 bytes (0x133a896): its corners now and those
 * of the frame before (FUN_013398d0 makes a plane of each, 0x133b77a and 0x133b875) */
struct Triangle016c70d0 {  /* derived name */
    Float4Data corners[3]; /* +0x0 */
    u8 unknown30[0x10];
    Float4Data before[3]; /* +0x40 */
    u8 unknown70[0x34];
    int reference;  /* +0xa4: which of the object's references it is of (0x133a89d) */
    unsigned index; /* +0xa8: its word among its node's attributes (0x133aa6e) */
    u8 unknownac[0x4];
};

/* derived names: the class whose vtable is at 0x16c70d0
 * (config/vtables.derived.base.txt), over the counted base (slot 2 is its
 * release, 0x69a0), 0x60 bytes (`mov edi, 0x60` before operator new in the
 * constructor of Object016aec40, FUN_0082fd70, and in FUN_013534f0): a
 * counted reference at +0x10, a locked array of counted references at +0x18
 * and two locked arrays at +0x30 and +0x48 whose elements have no
 * destructor. Its constructor, inlined at both sites, is the members' (each
 * array emptied, its owner the calling thread's heap, its lock made free:
 * 0x82fde4 to 0x82fe98); FUN_013534f0 value-initialises it (the 0x60 bytes
 * cleared first), so the constructor is implicit. Every function of the
 * class lies in the stretch of inline functions (the complete destructor
 * FUN_01345c70, the deleting one FUN_01345d90), so it declares no
 * destructor and the unit that constructs it emits the vtable and both: the
 * complete one costs 240 at the unit stage, under the hint's limit of 325,
 * and the deleting one holds it. The elements of the third array are not
 * traced. FUN_01345750 empties it (Object016cae48::reset's call at 0x1353820).
 * It is what a view draws: FUN_00c20c00 appends it to the view's holder, and
 * FUN_00a00010 sets its reference and gives it one record. */
class Object016c70d0 : public Counted00c238c0 /* derived name */
{
  public:
    /* +0x10: set from an object of a class over the counted base (the
     * argument compared first, `cmp rsi, rbx` at 0xa00094) */
    AtomicRef0045c470<Counted00c14bc0> held10;
    RefArray0134f620<Counted00760920>
        references18;                          /* +0x18: a set of hits' objects (FUN_00215f30) */
    Array01343a80<Record00217500> records30;   /* +0x30 */
    Array01343a80<Triangle016c70d0> triangles; /* +0x48 */

    /* what a triangle is of: the held object for every one while there are no references (0x133a88b
     * to 0x133a8ad) */
    Counted00c14bc0 *reference(int index) const /* derived name */
    {
        if (references18.size() != 0)
            return references18.at(index);
        return held10.get();
    }
};

void FUN_01345750(Object016c70d0 *self); /* derived name */

#endif
