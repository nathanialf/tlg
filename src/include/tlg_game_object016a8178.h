/* src/include/tlg_game_object016a8178.h: the class whose vtable is at
 * 0x16a8178 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8178_H
#define TLG_GAME_OBJECT016A8178_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9990.h"

/* derived names: the class whose vtable is at 0x16a8178
 * (config/vtables.derived.base.txt, stored by its constructor FUN_002dba90 and
 * its destructor FUN_002dbc50), derived from Object016a9990. Its fields are
 * traced where the destructor tears them down. The destructor is the
 * class's key function (leaf_002dbc50.cpp), so that unit emits the vtable
 * and the destructors. */
class Object016a8178 : public Object016a9990 /* derived name */
{
  public:
    virtual ~Object016a8178();

  private:
    Name name110; /* +0x110 */
    Name name114; /* +0x114 */
    u8 unknown118[0x28];
    Ref00503fb0<Object016b9108> held140; /* +0x140 */
    Name name148;                        /* +0x148 */
    Name name14c;                        /* +0x14c */
};

#endif
