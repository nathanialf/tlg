#ifndef TLG_GAME_EVENT00A104A0_H
#define TLG_GAME_EVENT00A104A0_H

#include "tlg_game_name.h"
#include "tlg_types.h"
#include "tlg_game_object016a7620.h"

/* derived names: a handler FUN_00a104a0 stores after its name's hash
 * (`lea rax, [rip + ...]; mov [rip + ...], rax` from 0xa10685 on; the table
 * at 0x5826b70), called by FUN_00a092d0 with the message itself (0xa093d4):
 * the message's second name is the node or object it is about */
typedef void (*Handler00a104a0)(Object016a7620 *event); /* derived name */

#endif
