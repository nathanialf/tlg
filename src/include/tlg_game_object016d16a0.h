/* src/include/tlg_game_object016d16a0.h: the class whose vtable is at
 * 0x16d16a0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D16A0_H
#define TLG_GAME_OBJECT016D16A0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16d16a0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ca2720,
 * where its constructor is inlined, and by its destructors FUN_013abe10 and
 * FUN_013abe70), registered as "Mesh" (regs.txt: 0x240 bytes, parent
 * "Entity", FUN_00e10cd0 0xe47a5c), derived from Object016b85e0 (the creator
 * calls that class's constructor 0xc55320 first). The destructor releases
 * its Name at +0x238, then tail-calls its base's destructor (0xc55550); it
 * is the class's key function, so leaf_013abe10.cpp emits the vtable. */
class Object016d16a0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the empty
     * Name at +0x238 and zero at +0x23c (one eight-byte store) */
    Object016d16a0(const Name &name) : Object016b85e0(name), isClosed(0) {}

    virtual ~Object016d16a0();

  private:
    Name name238; /* +0x238 */
    int isClosed; /* +0x23c: "isClosed"; 0 from the constructor */
};

extern Type00503fb0 *D_59453d0; /* derived name: the type of Object016d16a0 */

#endif
