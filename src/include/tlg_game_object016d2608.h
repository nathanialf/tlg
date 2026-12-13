/* src/include/tlg_game_object016d2608.h: the class whose vtable is at
 * 0x16d2608 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D2608_H
#define TLG_GAME_OBJECT016D2608_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016d2608
 * (config/vtables.derived.base.txt, stored by its creator FUN_00d768b0, where its
 * constructor is inlined), registered as "Wind" (regs.txt: 0x260 bytes,
 * parent "Entity", FUN_00d76a10 0xd76cd2), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x260 bytes,
 * `mov edi, 0x260` before operator new). Its destructor is not written. */
class Object016d2608 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then zero at +0x254 */
    Object016d2608(const Name &name) : Object016b85e0(name), unknown254(0) {}

    virtual ~Object016d2608();

  private:
    u8 unknown238[0x1c];
    int unknown254; /* +0x254: 0 from the constructor; not traced */
    u8 unknown258[0x8];
};

extern Type00503fb0 *D_598a040; /* derived name: the type of Object016d2608 */

#endif
