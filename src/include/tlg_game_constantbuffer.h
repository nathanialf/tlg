/* src/include/tlg_game_constantbuffer.h: a block of constants kept in
 * memory with the device buffer made for it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CONSTANTBUFFER_H
#define TLG_GAME_CONSTANTBUFFER_H

#include "tlg_types.h"
#include "tlg_game_jsunknown.h"
#include "tlg_game_shared.h"

/* derived names: Size bytes of constants and, right after them, the device
 * buffer of the same byte width that FUN_012ff2f0 makes into `buffer` (16
 * bytes at 0x901731 for +0x80 of Object016b0a98, leaf_00901550.cpp; 192 and
 * 96 at 0x9046fd and 0x904732 for +0x60 and +0x130 of Object016b0b08,
 * tlg_game_object016b0b08.h). The constructor clears both: the creators
 * store each block and its buffer together, ahead of the members that
 * follow (0x9011fb and 0x901204; 0x901413 to 0x90143f) */
template <unsigned Size> struct ConstantBuffer00901550 { /* derived name */

    ConstantBuffer00901550() : data() {}

    u8 data[Size];                       /* +0x0 */
    SharedRef00901550<JsUnknown> buffer; /* +Size */
};

#endif
