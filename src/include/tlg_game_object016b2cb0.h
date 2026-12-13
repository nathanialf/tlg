/* src/include/tlg_game_object016b2cb0.h: the class whose vtable is at
 * 0x16b2cb0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2CB0_H
#define TLG_GAME_OBJECT016B2CB0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016b2cb0
 * (config/vtables.base.txt, stored by its creator FUN_00a9a640, where its
 * constructor is inlined), registered as "Ai2InterestLocatorRoot" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_002370b0 0x250045), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x240 bytes,
 * `mov edi, 0x240` before operator new). Its destructor is not written. */
class Object016b2cb0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name; nothing else is stored */
    Object016b2cb0(const Name &name) : Object016b85e0(name) {}

    virtual ~Object016b2cb0();

  private:
    u8 unknown238[0x8];
};

extern Type00503fb0 *D_5829dd8; /* derived name: the type of Object016b2cb0 */

#endif
