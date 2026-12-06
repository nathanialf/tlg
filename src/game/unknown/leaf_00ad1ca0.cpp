/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_markerevent00ad3090.h"
#include "tlg_types.h"

/* derived names: a function FUN_00ad3090 stores the address of (lea at
 * 0xad4165): calls FUN_00ad4580 with the addresses of the fields at +0xc,
 * +0x10 and +0x14, as a tail call. The fields are the event's
 * (tlg_game_markerevent00ad3090.h). Class and method unknown. */
void FUN_00ad1ca0(MarkerEvent00ad3090 *event) /* derived name */
{
    FUN_00ad4580(&event->unknownc, &event->unknown10, &event->unknown14);
}
