/* src/include/tlg_game_object016d22f0.h: the class whose vtable is at 0x16d22f0 (game region;
 * docs/TARGETS.md). data is the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016D22F0_H
#define TLG_GAME_OBJECT016D22F0_H

#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16d22f0
 * (config/vtables.derived.base.txt, stored by FUN_00d48ef0), derived from
 * Object016b9108. Registered "SkeletonDataBind" (0x58 bytes, regs
 * FUN_00e10cd0 0xe49333): its file's data at +0x28. */
class Object016d22f0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d48ef0: the vptr, then the data emptied */
    Object016d22f0(const Name &name) : Object016b9108(name) {}

    virtual ~Object016d22f0();

  private:
    u8 unknown24[0x4];     /* not traced */
    FileData00d44b30 data; /* +0x28: registered */
};

extern Type00503fb0 *D_5948ec0;

#endif
