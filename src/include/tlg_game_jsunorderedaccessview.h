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
    u8 unknown38[0x84 - 0x38];
    u32 counterSlot;  /* derived name; +0x84: the index of its count (JsDeviceContext's slot 16) */
    u32 initialCount; /* derived name; +0x88 */
};

#endif
