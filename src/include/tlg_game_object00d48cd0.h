/* src/include/tlg_game_object00d48cd0.h: the class whose vtable is at
 * 0x16ba570, registered as SHGrid (game region; docs/TARGETS.md). Every name
 * here is derived but the registered members'. */
#ifndef TLG_GAME_OBJECT00D48CD0_H
#define TLG_GAME_OBJECT00D48CD0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16ba570
 * (config/vtables.derived.base.txt; stored by FUN_00d48af0 FUN_00d48cd0
 * FUN_00d48d10). Its type registers as "SHGrid" (FUN_00e10cd0 at 0xe3646d:
 * 0x280 bytes, parent Entity, the type at 0x5948d78) with the fields named
 * below. Its destructor (leaf_00d48cd0.cpp) runs 0x134f620 on the arrays at
 * +0x268 and +0x250 and then its base's, FUN_00c55550. */
class Object00d48cd0 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d48af0: the base built from the name out
     * of line (0xc55320), the vptr, then 1 at +0x238, the vector and the
     * first array's three words zero in one 32-byte store at +0x240, each
     * array's owner index and lock (0xd48bfd to 0xd48c89) */
    Object00d48cd0(const Name &name)
        : Object016b85e0(name), Flag(1), ProbeDiv(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    virtual ~Object00d48cd0();

  private:
    int Flag; /* +0x238: registered, kind 1 */
    u8 unknown23c[0x4];
    Float4 ProbeDiv; /* +0x240: registered, kind 7 */
    /* +0x250 and +0x268: both registered "Texture" (kind 12) */
    Array01343a80<Ref00503fb0<Object016b9108>> Texture;
    Array01343a80<Ref00503fb0<Object016b9108>> texture268; /* derived name */
};

extern Type00503fb0 *D_5948d78; /* the type of Object00d48cd0 (SHGrid) */

#endif
