/* src/include/tlg_game_heaps057c9f40.h: the heaps of the mesh sections (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HEAPS057C9F40_H
#define TLG_GAME_HEAPS057C9F40_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016b8c00.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_string01331840.h"

/* derived names: four heaps over the C library's allocator, made by the
 * game's start while the first is not there (0x1bdca6; their names stand
 * there), each put in by exchange (0x1bdcfa, 0x1bddca,
 * 0x1bde9a, 0x1bdf6a). FUN_00208600 (leaf_00208ba0.cpp's initialiser) clears
 * the references and registers 0x1346b00 for them, the destructor
 * AtomicRef0045c470's references share (0x208627) */
extern AtomicRef0045c470<Object016b8c00> D_57c9f40;
extern AtomicRef0045c470<Object016b8c00> D_57c9f20;
extern AtomicRef0045c470<Object016b8c00> D_57c9f48;
extern AtomicRef0045c470<Object016b8c00> D_57c9f50;

/* derived name: the heaps of the jobs that work on the mesh sections, one for
 * each: the same file's array (FUN_00208600 makes it at 0x2087bc and clears
 * its lock, 0x208801), defined in leaf_00208ba0.cpp behind the references */
extern Array01343a80<Ref00503fb0<Object016b8bb0>> D_57c9f58;

/* derived name: the heaps made, once, by the game's start (0x1bdca6 to
 * 0x1be18a in FUN_001bd010, its one caller; the executable has no copy of
 * its own). A function: its temporaries stand in slots the start's other
 * registrations use too (-0x1150 at 0x1be0c0 and 0x1bd408). The jobs' heaps
 * are made under the same test: it goes to the end of both (0x1bdcae) */
inline void initMeshSectionHeaps()
{
    if (D_57c9f40.get())
        return;
    D_57c9f40.set(new Object016b8c00("mesh_section"));
    D_57c9f20.set(new Object016b8c00("mesh_section_before"));
    D_57c9f48.set(new Object016b8c00("mesh_section_after"));
    D_57c9f50.set(new Object016b8c00("mesh_section_nearest"));

    /* a heap of 1 MiB for each job that can work on them at once (0x1be004).
     * The count is unsigned: it is asked for zero alone (0x1be019) */
    const unsigned jobs = D_5989c08->slot9();
    for (unsigned i = 0; i < jobs; ++i) {
        Object016b8bb0 *heap = new Object016b8bb0(String01331840("mesh_section_job_%0d", i).text);
        FUN_00c9e680(heap, D_57c9f40.get()->slot4(0x100000, 0x20, 1), 0x100000);
        D_57c9f58.push(Ref00503fb0<Object016b8bb0>(heap));
    }
}

#endif
