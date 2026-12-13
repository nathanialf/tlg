/* src/include/tlg_game_object016b2a28.h: the class whose vtable is at
 * 0x16b2a28 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2A28_H
#define TLG_GAME_OBJECT016B2A28_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016b2a28
 * (config/vtables.base.txt, stored by its creator FUN_00a91c90, where its
 * constructor is inlined), registered as "HitCheckEntity" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_002370b0 0x2726c5), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x240 bytes,
 * `mov edi, 0x240` before operator new). Its destructor is not written. */
class Object016b2a28 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name; nothing else is stored */
    Object016b2a28(const Name &name) : Object016b85e0(name) {}

    virtual ~Object016b2a28();

  private:
    u8 unknown238[0x8];
};

extern Type00503fb0 *D_5829680; /* derived name: the type of Object016b2a28 */

#endif
