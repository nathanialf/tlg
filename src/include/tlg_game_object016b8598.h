/* src/include/tlg_game_object016b8598.h: the class of the vtable at
 * 0x16b8598 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots, each 0x1af750 (the folded empty function). Its one
 * instance is D_17ac780, constant-initialised (its first word the vtable
 * pointer 0x16b85a8, no constructor stores it), the pointer the
 * registration FUN_00c52960 hands the registry (lea 0x17ac780 at 0xc54ddc,
 * its only reference in the text). The shape of Object016b79a8
 * (tlg_game_object016b79a8.h). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8598_H
#define TLG_GAME_OBJECT016B8598_H

class Object016b8598 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void slot1(); /* derived name; 0x1af750, not traced */
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b8598 D_17ac780;

#endif
