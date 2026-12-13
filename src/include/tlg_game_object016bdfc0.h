/* src/include/tlg_game_object016bdfc0.h: the class whose vtable is at 0x016bdfc0 (game region;
 * docs/TARGETS.md). The field names are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016BDFC0_H
#define TLG_GAME_OBJECT016BDFC0_H

#include "tlg_game_object01343880.h"
#include "tlg_lua_bindings.h"

/* derived names: the class whose vtable is at 0x16bdfc0
 * (config/vtables.derived.base.txt, stored by FUN_00e64c80), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own fields (from +0x34)
 * are not traced. */
class Object016bdfc0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e64c80: EntityExt's fields zero, the
     * colour white at full intensity, then the body's flags zero: the
     * flags and the colour's bytes merged into one quadword stored after
     * the intensity (0xe64db8, 0xe64dc0; LightVolumeExt, regs FUN_00e10cd0
     * 0xe31bbb: 0x40 bytes) */
    Object016bdfc0(const Name &name) : Object01343880(name), color(255, 255, 255, 255, 1.0f)
    {
        flags = 0;
    }

    virtual ~Object016bdfc0();

  private:
    u32 flags;           /* +0x34 */
    Color00c8abb0 color; /* +0x38 */
};

/* derived name: the type of Object016bdfc0 (LightVolumeExt) */
extern Type00503fb0 *D_5a8cf38;

#endif
