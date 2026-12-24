/* src/include/tlg_game_decalgroups.h: the nodes the decals are grouped under
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DECALGROUPS_H
#define TLG_GAME_DECALGROUPS_H

#include "tlg_game_object016b85e0.h"

/* derived names: the node "_decal_groups" made under the world, and under it
 * the group of each kind of decal. FUN_001bd010 holds all four in line
 * (0x1dadd4 to 0x1db003) and the executable keeps no copy. Each one's file is
 * read from its text's place: "_decal_groups" (0x15964c2) behind the materials
 * of FUN_007d9f00, "_decal_foot_print" (0x15ab6ae) and "_decal_particle_spot"
 * (0x15ab7cf) each between its group's type name and its own materials */
void createDecalGroups();                                  /* leaf_007d9450.cpp */
void createDecalFootPrintGroup(Object016b85e0 *parent);    /* leaf_00b0ccb0.cpp */
void createDecalParticleSpotGroup(Object016b85e0 *parent); /* leaf_00b0d9e0.cpp */

#endif
