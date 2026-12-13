/* src/include/tlg_game_object016cd900.h: the class whose vtable is at
 * 0x16cd900 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016CD900_H
#define TLG_GAME_OBJECT016CD900_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aed28.h"

/* derived names: the class whose vtable is at 0x016cd900
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b4960, where its
 * constructor is inlined), registered as "GazeVolume" (regs.txt: 0x590 bytes,
 * parent "Volume", FUN_009c42e0 0x9dca6d), derived from Object016aed28 (the creator calls
 * that class's constructor 0x83dcb0 first and allocates 0x590 bytes,
 * `mov edi, 0x590` before operator new). Its destructor is not written. */
class Object016cd900 : public Object016aed28 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then zero at +0x580 */
    Object016cd900(const Name &name) : Object016aed28(name), gazeFlag(0) {}

    virtual ~Object016cd900();

  private:
    unsigned gazeFlag; /* +0x580: "gazeFlag" */
    u8 unknown584[0xc];
};

extern Type00503fb0 *D_58223c0; /* derived name: the type of Object016cd900 */

#endif
