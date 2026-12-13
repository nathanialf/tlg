/* src/include/tlg_game_object016b2500.h: the class whose vtable is at
 * 0x16b2500 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2500_H
#define TLG_GAME_OBJECT016B2500_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016b2500
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a83c30, where its
 * constructor is inlined), registered as "Ai2AssistTargetLocatorRoot" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_002370b0 0x251eac), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x240 bytes,
 * `mov edi, 0x240` before operator new). Its destructor is not written. */
class Object016b2500 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then zero at +0x238 */
    Object016b2500(const Name &name) : Object016b85e0(name), trsType(0) {}

    virtual ~Object016b2500();

  private:
    int trsType; /* +0x238: "trsType"; 0 from the constructor */
    u8 unknown23c[0x4];
};

extern Type00503fb0 *D_5828e18; /* derived name: the type of Object016b2500 */

#endif
