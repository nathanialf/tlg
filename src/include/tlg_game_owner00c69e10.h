/* src/include/tlg_game_owner00c69e10.h: the buffer objects' owner with up to
 * 16 slots (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER00C69E10_H
#define TLG_GAME_OWNER00C69E10_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016baa48.h"

/* derived names: what FUN_00d51e60 makes its buffer object from: the count
 * of elements at +0x58; not traced */
struct Source00d51e60 { /* derived name */
    u8 unknown0[0x58];
    unsigned count; /* +0x58 */
};

/* derived names: an object over Object016ba268 (its name at +0xc, the
 * object at +0x38 handed back by FUN_00d51e60) with up to 16 slots of
 * counted references another thread may replace (the array at +0x60) and
 * the mask of the slots that hold something other than the game's default
 * (+0x78); 15 functions call FUN_00c69e10 (FUN_0021c670, FUN_0081b3a0 and
 * on); the class is not traced */
class Owner00c69e10 : public Object016ba268 /* derived name */
{
  public:
    /* FUN_00d51e60 (leaf_00d51e60.cpp) */
    void FUN_00d51e60(const Source00d51e60 *source);

    u8 unknown40[0x20];
    Array05943280<AtomicRef0045c470<Object016b9108>> slots; /* +0x60 */
    unsigned mask78;                                        /* +0x78 */
};

/* the slot at the index set (leaf_00c69e10.cpp) */
void FUN_00c69e10(Owner00c69e10 *self, int index, Object016baa48 *object); /* derived name */

#endif
