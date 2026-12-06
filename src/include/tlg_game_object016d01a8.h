/* src/include/tlg_game_object016d01a8.h: the class whose vtable is at
 * 0x16d01a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D01A8_H
#define TLG_GAME_OBJECT016D01A8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16d01a8
 * (config/vtables.derived.base.txt, stored by FUN_00b8c400 and
 * FUN_0139dbd0): two slots, the destructors. Its fields are traced only
 * where the destructor tears them down, the last first: three Names from
 * +0x28c, an array of plain values at +0x140 (its block given back; the
 * element is not traced), a counted reference at +0x130 and a Name at
 * +0x8. The rest is not traced. The class over it whose vtable is at
 * 0x16b7148 (tlg_game_object016b7148.h) tail-calls its destructor. */
class Object016d01a8 /* derived name */
{
  public:
    virtual ~Object016d01a8();

  private:
    Name name8; /* +0x8 */
    u8 unknownc[0x124];
    Ref00503fb0<Object016b9108> held130; /* +0x130 */
    u8 unknown138[0x8];
    Array05943280<u32> unknown140; /* +0x140 */
    u8 unknown158[0x134];
    Name name28c; /* +0x28c */
    Name name290; /* +0x290 */
    Name name294; /* +0x294 */
};

#endif
