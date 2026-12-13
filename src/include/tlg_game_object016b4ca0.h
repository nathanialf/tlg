/* src/include/tlg_game_object016b4ca0.h: the class whose vtable is at 0x016b4ca0 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016B4CA0_H
#define TLG_GAME_OBJECT016B4CA0_H

#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16b4ca0
 * (config/vtables.derived.base.txt, stored by FUN_00b0eda0), derived from
 * Object016cc130. Registered "DecalFx" (0x60 bytes, regs FUN_0085eb50
 * 0x869ac1): a mode and an index. Its destructor is the base's (slot 0 is
 * FUN_01370c30, Object016cc130's complete destructor); slot 5 (FUN_00b0ef80,
 * not written) is its own and the class's key function. */
class Object016b4ca0 : public Object016cc130 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b0eda0: the base built from the name,
     * the vptr, then the mode and the index zero in one quadword store
     * (0xb0ef2f to 0xb0ef39) */
    Object016b4ca0(const Name &name) : Object016cc130(name), mode(0), index(0) {}

    virtual int slot5(Argument016cc130 *argument);

  private:
    int mode;  /* +0x58 */
    int index; /* +0x5c */
};

#endif
