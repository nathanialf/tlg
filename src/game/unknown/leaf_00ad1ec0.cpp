/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_markerevent00ad3090.h"

/* derived names: the handler for the marker
 * "Marker.phy_DetachSoldierParts.enter": FUN_00ad3090 stores its address at
 * 0x582cae8 (lea at 0xad4228), beside the int at 0x582cae0 that holds the
 * result of FUN_013baad0 for that name (its hash from FUN_013bad90, its length
 * 35 in edx). It calls FUN_00ad47b0 with its argument and two 32-bit zeros
 * (FUN_00ad47b0 keeps esi and edx as 32-bit values) as a tail call. The
 * argument is the marker's event. Owner and meaning
 * unknown. */
void FUN_00ad1ec0(MarkerEvent00ad3090 *event) /* derived name */
{
    FUN_00ad47b0(event, 0, 0);
}
