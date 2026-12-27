/* src/include/tlg_game_projectiles00a14760.h: a projectile the physics holds
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PROJECTILES00A14760_H
#define TLG_GAME_PROJECTILES00A14760_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived name: a component: the script's list names the node that holds it (FUN_00a14760: +0x28,
 * then the name at +0xc) and asks its int at +0x30 */
struct Projectile00a14760 : Object01343880 {
    u8 unknown34[0x48];
    bool unknown7c; /* +0x7c */
};

#endif
