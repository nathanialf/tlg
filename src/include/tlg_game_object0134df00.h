/* src/include/tlg_game_object0134df00.h: a counted object that holds two
 * references, emptied by FUN_0134df00 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT0134DF00_H
#define TLG_GAME_OBJECT0134DF00_H

#include "tlg_game_node.h"

/* derived names: counted (FUN_0037b420 drops references to it: the count at
 * +0x8, slot 2 at the last), with the counted references at +0x10 and +0x18
 * another thread may replace; the referenced objects' classes and the rest
 * are not traced */
class Object0134df00 : public Counted00c14bc0 /* derived name */
{
  public:
    AtomicRef0045c470<Object016b9108> unknown10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> unknown18; /* +0x18 */
};

static_assert(__builtin_offsetof(Object0134df00, unknown10) == 0x10 &&
                  __builtin_offsetof(Object0134df00, unknown18) == 0x18,
              "the two references FUN_0134df00 empties");

/* both references emptied, the first first (leaf_0134df00.cpp) */
void FUN_0134df00(Object0134df00 *self); /* derived name */

#endif
