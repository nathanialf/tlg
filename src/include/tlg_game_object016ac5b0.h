/* src/include/tlg_game_object016ac5b0.h: the class whose vtable is at 0x16ac5b0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AC5B0_H
#define TLG_GAME_OBJECT016AC5B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7810.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16ac5b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_0069b4c0 and
 * its destructor FUN_0069b740), derived from Object016c7810 (the destructor
 * ends with a jump to that class's, FUN_006e1270). 0xb0 bytes (`mov edi,
 * 0xb0` before operator new in the creator). Two names, three arrays of
 * names (each with its owner index from the thread's heap and its lock
 * free from the creator) and five names more, released by the destructor
 * from the last. The destructor is the class's key function
 * (leaf_0069b740.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016ac5b0 : public Object016c7810 /* derived name */
{
  public:
    virtual ~Object016ac5b0();

  private:
    int flags44;                 /* +0x44: bit 0 set by the creator */
    Name name48;                 /* +0x48 */
    Name name4c;                 /* +0x4c */
    Array01343a80<Name> names50; /* +0x50 */
    Array01343a80<Name> names68; /* +0x68 */
    Array01343a80<Name> names80; /* +0x80 */
    Name names98[5];             /* +0x98 */
};

#endif
