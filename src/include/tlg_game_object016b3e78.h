/* src/include/tlg_game_object016b3e78.h: the class whose vtable is at 0x016b3e78 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3E78_H
#define TLG_GAME_OBJECT016B3E78_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b3e78
 * (config/vtables.derived.base.txt, stored by FUN_00ae85a0 FUN_00ae8740), derived
 * from Object016b9108: its slots 2 to 4 are the base's. Its own fields from
 * +0x24 are traced only where its destructor tears them down (the array of
 * counted references at +0x28); the rest are not traced. */
class Object016b3e78 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae85a0: the base built from the name, the
     * vptr, the array cleared with its owner index and its lock free,
     * then the body's kind 0x46 (0xae86f2 to 0xae86fa) */
    Object016b3e78(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x46;
    }

    virtual ~Object016b3e78();

  private:
    Array01343a80<Ref00503fb0<Object016b9108>>
        references28; /* +0x28: emptied by the destructor's body */
};

/* derived name: the type of Object016b3e78 (CustomAnimationMulN, regs
 * FUN_005ccd60 0x5cf9d5) */
extern Type00503fb0 *D_582e8d8;

#endif
