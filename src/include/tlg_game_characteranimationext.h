/* src/include/tlg_game_characteranimationext.h: the components of the
 * types "AnimationExt" and "CharacterAnimationExt" (game region;
 * docs/TARGETS.md). The type and field names are the registrations'
 * (FUN_00cbb0e0): "AnimationExt" (FUN_00be6470, 0xbe6be4; size 0x3aa0,
 * parent "EntityExt", the global D_58b65c0) and "CharacterAnimationExt"
 * (FUN_00523080, 0x525379; size 0x4e40, parent "AnimationExt", the global
 * D_57db090, stored at 0x52537e). Only the members a written function
 * reads are laid out; the rest is not traced. */
#ifndef TLG_GAME_CHARACTERANIMATIONEXT_H
#define TLG_GAME_CHARACTERANIMATIONEXT_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

class Owner05943280; /* tlg_game_block.h */

/* the type "CharacterAnimationExt" registers (0x52537e) */
extern Type00503fb0 *D_57db090;

struct AnimationExt : Component00503fb0 {
    /* +0x34 to +0x88: not traced ("BhvNode" references at +0x60 and +0x68) */
    u8 unknown34[0x54];
    Name userdata; /* +0x88 */
    u8 unknown8c[0xf4];
    /* +0x180: the heap FUN_00be8770 takes its block of transforms from */
    Owner05943280 *heap; /* derived name */
};

struct CharacterAnimationExt : AnimationExt {};

#endif
