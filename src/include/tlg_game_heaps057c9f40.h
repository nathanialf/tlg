/* src/include/tlg_game_heaps057c9f40.h: the heaps of the mesh sections (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HEAPS057C9F40_H
#define TLG_GAME_HEAPS057C9F40_H

#include "tlg_game_node.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016b8c00.h"

/* derived names: four heaps over the C library's allocator, made by the
 * game's start while the first is not there (0x1bdca6; their names stand
 * there), each put in by exchange (0x1bdcfa, 0x1bddca,
 * 0x1bde9a, 0x1bdf6a). FUN_00208600 (not written) clears the references and
 * registers 0x1346b00 for them, the destructor AtomicRef0045c470's
 * references share (0x208627) */
extern AtomicRef0045c470<Object016b8c00> D_57c9f40;
extern AtomicRef0045c470<Object016b8c00> D_57c9f20;
extern AtomicRef0045c470<Object016b8c00> D_57c9f48;
extern AtomicRef0045c470<Object016b8c00> D_57c9f50;

/* derived name: a heap entered in the list of the jobs' heaps
 * (leaf_0020d3d0.cpp) */
void FUN_0020d3d0(const Ref00503fb0<Object016b8bb0> &heap);

#endif
