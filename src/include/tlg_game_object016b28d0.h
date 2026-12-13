/* src/include/tlg_game_object016b28d0.h: the class whose vtable is at
 * 0x16b28d0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B28D0_H
#define TLG_GAME_OBJECT016B28D0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016b28d0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a85a30, where its
 * constructor is inlined), registered as "Ai2HungryEntity" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_002370b0 0x254a79), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x240 bytes,
 * `mov edi, 0x240` before operator new). Its destructor is not written. */
class Object016b28d0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then -1.0 at +0x238 */
    Object016b28d0(const Name &name) : Object016b85e0(name), gazeTime(-1.0f) {}

    virtual ~Object016b28d0();

  private:
    float gazeTime; /* +0x238: "gazeTime"; -1.0 from the constructor */
    u8 unknown23c[0x4];
};

extern Type00503fb0 *D_5829008; /* derived name: the type of Object016b28d0 */

#endif
