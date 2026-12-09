#ifndef TLG_GAME_EVENT00A104A0_H
#define TLG_GAME_EVENT00A104A0_H

#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived names: what the handlers FUN_00a104a0 stores after their names'
 * hashes are given (`lea rax, [rip + ...]; mov [rip + ...], rax` from
 * 0xa10685 on; the table at 0x5826b70): the event names the node or object
 * it is about at +0x10 and carries a second name at +0x14. */
struct Event00a104a0 { /* derived name */
    u8 unknown0[0x10];
    Name unknown10; /* +0x10: the node the event is about */
    Name unknown14; /* +0x14 */
};

#endif
