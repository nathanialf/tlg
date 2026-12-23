/* src/include/tlg_game_object016bdee0.h: the class whose vtable is at 0x016bdee0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BDEE0_H
#define TLG_GAME_OBJECT016BDEE0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_particleswing.h"

/* derived names: the class whose vtable is at 0x16bdee0
 * (config/vtables.derived.base.txt, stored by FUN_00e643c0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields (from
 * +0x24) are not traced. */
class Object016bdee0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e643c0: position and rotation zero,
     * scale one (Instance, regs FUN_00e10cd0 0xe28af3: 0x48 bytes) */
    Object016bdee0(const Name &name)
        : Object016b9108(name), position(0.0f, 0.0f, 0.0f), rotation(0.0f, 0.0f, 0.0f),
          scale(1.0f, 1.0f, 1.0f)
    {
    }

    virtual ~Object016bdee0();

  private:
    Float3 position; /* +0x24 */
    Float3 rotation; /* +0x30 */
    Float3 scale;    /* +0x3c */
};

/* derived name: the type of Object016bdee0 (Instance) */
extern Type00503fb0 *D_5a8cef0;

#endif
