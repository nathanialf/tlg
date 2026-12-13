/* src/include/tlg_game_object016bdf18.h: the class whose vtable is at
 * 0x16bdf18 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016BDF18_H
#define TLG_GAME_OBJECT016BDF18_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016bdf18
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e64640, where its
 * constructor is inlined), registered as "InstanceGroup" (regs.txt: 0x260 bytes,
 * parent "Entity", FUN_00e10cd0 0xe28ec5), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x260 bytes,
 * `mov edi, 0x260` before operator new). Its destructor is not written. */
class Object016bdf18 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then an empty
     * box at +0x240 (one 32-byte store from the constant at 0x14e8e80) */
    Object016bdf18(const Name &name)
        : Object016b85e0(name), minimum(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f),
          maximum(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f)
    {
    }

    virtual ~Object016bdf18();

  private:
    u8 unknown238[0x8];
    Float4A minimum; /* +0x240: (1e9, 1e9, 1e9, 1) from the constructor */
    Float4A maximum; /* +0x250: (-1e9, -1e9, -1e9, 1) from the constructor */
};

extern Type00503fb0 *D_5a8cef8; /* derived name: the type of Object016bdf18 */

#endif
