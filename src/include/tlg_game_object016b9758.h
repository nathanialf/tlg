/* src/include/tlg_game_object016b9758.h: the class of the vtable at
 * 0x16b9758 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00cef1b0
 * (leaf_00cef1b0.cpp: the span set in the argument) and 0x1af750 again. Its one instance is
 * D_17ac808, constant-initialised (its first word the vtable pointer 0x16b9768,
 * no constructor stores it), the pointer the registration FUN_00cee470 hands
 * the registry (lea 0x17ac808 at 0xcee80e, its only reference in the text).
 * The shape of Object016b79a8 (tlg_game_object016b79a8.h). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016B9758_H
#define TLG_GAME_OBJECT016B9758_H

struct Argument00cef1b0; /* leaf_00cef1b0.cpp */

class Object016b9758 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00cef1b0(Argument00cef1b0 *argument);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b9758 D_17ac808;

#endif
