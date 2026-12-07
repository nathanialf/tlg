/* src/include/tlg_game_asset00dfa570.h: the texture asset the renderer
 * makes its textures from (leaf_00dfa570.cpp's FUN_00dfa570 and
 * FUN_00bafb90; game region, docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ASSET00DFA570_H
#define TLG_GAME_ASSET00DFA570_H

#include "tlg_types.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_object016b9108.h"

struct Level00d6eeb0; /* derived name (tlg_game_object00d6eeb0.h) */

/* derived names: a texture asset: the flag 2 at +0x16 set once it is
 * released to this thread (FUN_00cbd050), its flags at +0x20 (slot 5 run
 * for any), the texture made from it at +0x38, its data at +0x40, a format
 * at +0x50 and its levels at +0x68, Object00d6eeb0's */
class Asset00dfa570 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(); /* derived name: not traced */

    u8 unknown24[0x38 - 0x24];
    Object016b7840 *texture; /* +0x38 */
    void *data;              /* +0x40 */
    u8 unknown48[0x8];
    int format; /* +0x50 */
    u8 unknown54[0x68 - 0x54];
    Level00d6eeb0 *levels; /* +0x68 */
};

#endif
