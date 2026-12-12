/* src/include/tlg_game_object0082f900.h: the class whose vtable is at 0x16aebe0 and whose
 * complete destructor is 0x82f900 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT0082F900_H
#define TLG_GAME_OBJECT0082F900_H

#include "tlg_game_object01343880.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16aebe0
 * (config/vtables.derived.base.txt, the class named for its complete
 * destructor 0x82f900 as that row names it, D15; stored by FUN_0082f780 FUN_0082f900 FUN_0082fa20), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's); slot 9 its
 * own (declared).
 * Its own fields are traced only where its destructor FUN_0082f900 tears them
 * down (the counted reference at +0x40); the rest are not traced. */
class Object0082f900 : public Object01343880 /* derived name */
{
  public:
    /* the mode 0, the time 1 and no reference, then the class's mark (bit 0
     * at +0x16) set (FUN_0082f780, which makes one, and Object016aecc8's
     * constructor hold it in line: 0x82f89b to 0x82f8c6). Defined in
     * leaf_0082f900.cpp, the class's own file: its holders take it in line
     * only at the link, where the vptr store it leaves (dead under the
     * holder's) still parts the zeros around it when MemCpyOpt runs, before
     * DSE (Object016aec68's constructor 0x8373c0: +0x28, +0x30 and +0x34
     * stored apart) */
    Object0082f900(const Name &name);

    virtual ~Object0082f900();
    /* FUN_0082fb30 (leaf_0082f900.cpp): the time at +0x38 run down by the
     * step, then the work of the mode at +0x34 */
    virtual void slot9(float step); /* derived name */

  private:
    int mode;   /* +0x34: 0, 1 or 2 (slot 9) */
    float time; /* +0x38: run down by slot 9 */
    u8 unknown3c[0x4];
    /* +0x40: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held40;
};

#endif
