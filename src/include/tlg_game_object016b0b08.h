/* src/include/tlg_game_object016b0b08.h: the class whose vtable is at
 * 0x16b0b08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0B08_H
#define TLG_GAME_OBJECT016B0B08_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_record01374420.h"
#include "tlg_game_shared.h"

/* derived names: the class whose vtable is at 0x16b0b08
 * (config/vtables.derived.base.txt, stored by its creator FUN_009012d0 and its
 * destructor FUN_00903940), derived from Object016b8d40. 0x260 bytes (`mov
 * edi, 0x260` before operator new in the creator). Its fields are traced
 * where the destructor tears them down. The destructor is the class's key
 * function (leaf_00903940.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016b0b08 : public Object016b8d40 /* derived name */
{
  public:
    virtual ~Object016b0b08();

    /* the sum of the records' ints at +0x18, each shifted left by 16, under
     * the array's lock (called by FUN_00532bf0 and FUN_005330f0) */
    int FUN_00904990();

  private:
    u8 unknown58[0xc8];
    SharedRef00901550<JsUnknown> shared120; /* +0x120: zero from the creator */
    u8 unknown128[0x68];
    SharedRef00901550<JsUnknown> shared190; /* +0x190: zero from the creator */
    u8 unknown198[0x8];
    Array01343a80<Record01374420> records1a0; /* +0x1a0 */
    u8 unknown1b8[0x20];
    Ref00503fb0<Object016b9108> held1d8; /* +0x1d8 */
    Ref00503fb0<Object016b9108> held1e0; /* +0x1e0 */
    Ref00503fb0<Object016b9108> held1e8; /* +0x1e8 */
    Ref00503fb0<Object016b9108> held1f0; /* +0x1f0 */
    u8 unknown1f8[0x68];
};

#endif
