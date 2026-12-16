/* src/include/tlg_game_effectrenderer.h: the registered EffectRenderer (game
 * region; docs/TARGETS.md). The class and field names are the
 * registration's (type record 0x59389c0, 0x240 bytes, parent "Entity",
 * fields "flags" at +0x238 and "alive" at +0x23c: regs.txt); its vtable is
 * not identified. */
#ifndef TLG_GAME_EFFECTRENDERER_H
#define TLG_GAME_EFFECTRENDERER_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

class EffectRenderer : public Object016b85e0
{
  public:
    /* inlined in its classes' creators (FUN_00c2a730: `mov dword
     * [rbx+0x238], 0; mov dword [rbx+0x23c], 1` after the base's
     * constructor 0xc55320, before the derived class's vptr) */
    EffectRenderer(const Name &name) : Object016b85e0(name), flags(0), alive(1) {}

  public:
    u32 flags; /* +0x238 */
    int alive; /* +0x23c: cleared by FUN_00815210 */
};

#endif
