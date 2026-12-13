/* src/include/tlg_game_object016b6058.h: the class whose vtable is at 0x016b6058 (game region;
 * docs/TARGETS.md). Pos and Rot are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B6058_H
#define TLG_GAME_OBJECT016B6058_H

#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b6058
 * (config/vtables.derived.base.txt, stored by FUN_00b44ae0), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own fields (from +0x34)
 * are not traced. */
class Object016b6058 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b44ae0: EntityExt's fields zero, then Pos
     * and Rot in one 32-byte store and the int at +0x60 (PABoneDbgExt, regs
     * FUN_009c42e0 0x9ef2c7: 0x70 bytes) */
    Object016b6058(const Name &name) : Object01343880(name), unknown60(0)
    {
        Pos = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        Rot = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016b6058();

  private:
    u8 unknown34[0xc]; /* not traced */
    Float4A Pos;       /* +0x40: registered */
    Float4A Rot;       /* +0x50: registered */
    int unknown60;     /* +0x60: zero from the constructor; not traced */
};

/* derived name: the type of Object016b6058 (PABoneDbgExt) */
extern Type00503fb0 *D_5833940;

#endif
