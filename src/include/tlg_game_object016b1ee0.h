/* src/include/tlg_game_object016b1ee0.h: the class whose vtable is at
 * 0x16b1ee0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B1EE0_H
#define TLG_GAME_OBJECT016B1EE0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16b1ee0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a51c80,
 * where its constructor is inlined, and by its destructors FUN_00a51de0 and
 * FUN_00a51e40), registered as "SND_SubVolumeRoot2" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_00a31aa0 0xa34579), derived from Object016b85e0 (the
 * creator calls that class's constructor 0xc55320 first). The destructor
 * releases its Name at +0x238, then tail-calls its base's destructor
 * (0xc55550); it is the class's key function, so leaf_00a51de0.cpp emits the
 * vtable. */
class Object016b1ee0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the empty
     * Name at +0x238 */
    Object016b1ee0(const Name &name) : Object016b85e0(name) {}

    virtual ~Object016b1ee0();

  private:
    Name usage; /* +0x238: "usage" */
};

extern Type00503fb0 *D_5827ce0; /* derived name: the type of Object016b1ee0 */

#endif
