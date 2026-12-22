/* src/include/tlg_game_object016a9958.h: the class whose vtable is at 0x16a9958
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9958_H
#define TLG_GAME_OBJECT016A9958_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a91c8.h"

/* derived names: the class whose vtable is at 0x16a9958
 * (config/vtables.derived.base.txt, stored by FUN_00429e00 FUN_0042ad50), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its type is registered
 * as "HitActionParamsList_Player" (FUN_002370b0 at 0x281e73, 0xd8 bytes,
 * the type's record at 0x57d4668), with eleven fields of the type
 * "HitActionParams" at +0x28 to +0x78: the constructor makes one for each,
 * keeps the references' addresses in the table at +0x80 and sets the
 * objects through it from the lists of func_0042b390.cpp. */
class Object016a9958 : public Object016b9108 /* derived name */
{
  public:
    Object016a9958(const Name &name); /* FUN_00429e00, its row named after it (D15) */
    virtual ~Object016a9958();

  private:
    static const int COUNT = 11; /* derived name */

    u8 unknown24[0x4];
    AtomicRef0045c470<Object016a91c8> params28;     /* +0x28 */
    AtomicRef0045c470<Object016a91c8> params30;     /* +0x30 */
    AtomicRef0045c470<Object016a91c8> params38;     /* +0x38 */
    AtomicRef0045c470<Object016a91c8> params40;     /* +0x40 */
    AtomicRef0045c470<Object016a91c8> params48;     /* +0x48 */
    AtomicRef0045c470<Object016a91c8> params50;     /* +0x50 */
    AtomicRef0045c470<Object016a91c8> params58;     /* +0x58 */
    AtomicRef0045c470<Object016a91c8> params60;     /* +0x60 */
    AtomicRef0045c470<Object016a91c8> params68;     /* +0x68 */
    AtomicRef0045c470<Object016a91c8> params70;     /* +0x70 */
    AtomicRef0045c470<Object016a91c8> params78;     /* +0x78 */
    AtomicRef0045c470<Object016a91c8> *list[COUNT]; /* +0x80: the references above, in order */
};

#endif
