/* src/include/tlg_game_object016b8088.h: the class whose vtable is at 0x016b8088 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8088_H
#define TLG_GAME_OBJECT016B8088_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b8088
 * (config/vtables.derived.base.txt, stored by FUN_00c1af80), BhvNode by
 * its registration (0x5938140: 0x28 bytes): the kind at +0x24
 * (Object016b9108Kind's). Its slots 2 to 4 are the root's, slots 5 to 6 its
 * own (declared; their bodies are not written here); the kinds' classes
 * share those two slots. */
class Object016b8088 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00c1af80: the vptr, the kind zero
     * (0xc1b09b, 0xc1b09e) */
    Object016b8088(const Name &name) : Object016b9108Kind(name) {}

    virtual ~Object016b8088();
    virtual void slot5(); /* derived name; FUN_00c1b340, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */
};

extern Type00503fb0 *D_5938140;

#endif
