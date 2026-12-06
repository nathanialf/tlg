/* src/include/tlg_game_condor0031e070.h: the condor and the paths it keeps
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CONDOR0031E070_H
#define TLG_GAME_CONDOR0031E070_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"

/* derived names: the condor (D_57cc6c8's type) as its functions read it:
 * the paths it was given at +0x628 (a reference each; push's out-of-line
 * instance is 0x2a8510) and at +0x640 a mask of them, bit i set for the
 * path at i while it is in use (FUN_0031db80 sets it, FUN_0031e070 clears
 * it) */
class Condor0031e070 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x604];
    Array05943280<Ref00503fb0<Object016ab1d8>> paths; /* +0x628 */
    u64 pathMask;                                     /* +0x640 */
};

extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

/* a path not in use, its index through `index`: the first whose bit is
 * clear, else one made and appended while there are fewer than 64
 * (leaf_0031db80.cpp) */
Object016ab1d8 *FUN_0031db80(Condor0031e070 *condor, unsigned long *index); /* derived name */

#endif
