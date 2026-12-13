/* src/include/tlg_game_object016b23c0.h: the class whose vtable is at 0x16b23c0 (game region;
 * docs/TARGETS.md). position and direction are the registration's; the
 * others are derived. */
#ifndef TLG_GAME_OBJECT016B23C0_H
#define TLG_GAME_OBJECT016B23C0_H

#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b23c0
 * (config/vtables.derived.base.txt, stored by FUN_00a7aff0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Registered
 * "Ai2AreaInfoResult" (0x50 bytes, regs FUN_002370b0 0x2453e1). */
class Object016b23c0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a7aff0: the vptr, then position and
     * direction in one 32-byte store (0xa7b10f, 0xa7b112) */
    Object016b23c0(const Name &name) : Object016b9108(name)
    {
        position = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        direction = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016b23c0();

  private:
    u8 unknown24[0xc]; /* not traced */
    Float4A position;  /* +0x30: registered */
    Float4A direction; /* +0x40: registered */
};

#endif
