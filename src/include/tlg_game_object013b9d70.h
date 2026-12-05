/* src/include/tlg_game_object013b9d70.h: the class whose destructor is
 * 0x13b9d70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013B9D70_H
#define TLG_GAME_OBJECT013B9D70_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: the class whose destructor is the one at 0x13b9d70 (its
 * row named for it, D15); its constructor FUN_00d5f7d0 stores the vtable at
 * 0x16ba8e0. Slots 2 and 3 are FUN_00d5fad0 and FUN_00d5fb70, the virtuals
 * named by their first implementation; the classes derived from it override
 * them. 0x298 bytes (Object00eb3c90's own fields start there). Its fields are
 * traced only where a derived class's destructor reaches them. */
class Object013b9d70 /* derived name */
{
  public:
    virtual ~Object013b9d70();
    virtual void FUN_00d5fad0(); /* derived name; slot 2, not traced */
    virtual void FUN_00d5fb70(); /* derived name; slot 3, not traced */

  private:
    u8 unknown8[0x160];

  protected:
    /* +0x168: a counted reference another thread may replace; released by
     * the destructor 0x13b9d70 (`mov r14, [r12+0x168]; mov qword
     * [r12+0x168], 0`), emptied first by Object00eb3c90's */
    AtomicRef0045c470<Object016b9108> reference168;

  private:
    u8 unknown170[0x128];
};

#endif
