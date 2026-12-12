/* src/include/tlg_game_jsunorderedaccessview.h: the render's unordered
 * access view, named by its source file (render/ps4/JsUnorderedAccessView.cpp,
 * the home of its creator FUN_01324860 in config/homes.base.txt). The creator
 * stores the vtables of JsUnknown, Object0130acb0 and then 0x16d8090 (its own,
 * the row _ZTV21JsUnorderedAccessView, config/vtables.derived.base.txt), sets
 * the count at +0x8 to 1 and hands the view back through its third argument
 * (`mov [r14], r15`). The render units' device makers (tlg_game_jsdesc.h)
 * hand back this class; the contexts bind it and read its initial count at
 * +0x88. */
#ifndef TLG_GAME_JSUNORDEREDACCESSVIEW_H
#define TLG_GAME_JSUNORDEREDACCESSVIEW_H

#include "tlg_types.h"

#include "tlg_game_object0130acb0.h"

class Object016c3be0;

class JsUnorderedAccessView : public Object0130acb0
{
  public:
    /* derived name; +0x30: the resource viewed (its state at +0x124 read
     * by FUN_01496c10, PrepareDispatch's call for each bound view) */
    Object016c3be0 *resource;
    /* derived names, as FUN_0131cdb0 binds the view: a word kept by the
     * context for its slot (+0x38), the view's kind (+0x44: 1 is bound as
     * a buffer, the others as a texture), its flags (+0x50: bit 1, the
     * count set from the initial count) and the library's descriptors, a
     * texture's eight words at +0x54 and a buffer's four at +0x74 */
    u64 unknown38;
    u8 unknown40[0x44 - 0x40];
    u32 kind;
    u8 unknown48[0x50 - 0x48];
    u32 flags;
    u32 texture[8];
    u32 buffer[4];
    u32 counterSlot;  /* derived name; +0x84: the index of its count (JsDeviceContext's slot 16) */
    u32 initialCount; /* derived name; +0x88 */
};

#endif
