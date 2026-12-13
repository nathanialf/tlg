/* src/include/tlg_game_object00a073a0.h: the holder whose complete
 * destructor is 0xa073a0 and the class its first array references (moved
 * from leaf_00a073a0.cpp and leaf_00a07710.cpp; game region,
 * docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00A073A0_H
#define TLG_GAME_OBJECT00A073A0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* the class the array at +0x10 of the holder references; not traced */
class Value00a07710 : public Object016b9108 /* derived name */
{
};

/* the complete destructor of a class whose vtable is at 0x16b1ba0
 * (config/vtables.derived.base.txt; stored by FUN_001bd010 FUN_00a073a0
 * FUN_00a07510), slot 0 of it: it stores the vtable, calls the class's
 * FUN_00a073e0 on the object, then runs the destructors of its members in
 * reverse order, 0x134f620 on the one at +0x28 and on the one at +0x10.
 * FUN_00a07510, slot 1, is the deleting one. The destructor is the class's
 * key function, so leaf_00a073a0.cpp emits the vtable. */
class Object00a073a0 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00a073a0();
    void FUN_00a073e0(); /* derived name */

  private:
    RefArray0134f620<Value00a07710> unknown10; /* +0x10, its lock at +0x24 */
    Object0134f620 unknown28;                  /* +0x28 */
};

#endif
