/* src/include/tlg_game_object016bd720.h: the class whose vtable is at 0x016bd720 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016BD720_H
#define TLG_GAME_OBJECT016BD720_H

#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bd720
 * (config/vtables.derived.base.txt), BhvParallel by its registration
 * (0x598ca40: 0x48 bytes, parent BhvNode; +0x28 successMode, +0x2c
 * failureMode, +0x30 BhvNode), over Object016b9108Kind: an array
 * of counted references at +0x30 whose elements its destructor's body
 * releases, the block kept for the array's own destructor (0x134f620).
 * FUN_00e0e800, slot 1, is the deleting destructor. Slot 5 (FUN_00e0e820)
 * runs the children; the words at +0x28 and +0x2c say whether one child's
 * end of either kind (2, 3) ends the node or all of them must. */
class Object016bd720 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0e4d0: the kind zero, the vptr, the
     * children empty with their owner index and their lock, then the body's
     * kind 3 with +0x28 one (one quadword, 0xe0e636) and +0x2c zero */
    Object016bd720(const Name &name) : Object016b9108Kind(name)
    {
        kind = 3;
        allEnd2 = 1;
        allEnd3 = 0;
    }

    virtual ~Object016bd720();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00e0e820 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    int allEnd2; /* +0x28: nonzero, the node ends 2 only when every child has (derived name) */
    int allEnd3; /* +0x2c: likewise for 3 (derived name) */
    Array01343a80<Ref00503fb0<Object016b9108>> children; /* +0x30 (derived name) */
};

extern Type00503fb0 *D_598ca40;

#endif
