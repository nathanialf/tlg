/* src/include/tlg_game_debuggeometries057c9c60.h: the "DebugGeometry" objects
 * in use and the node they stand under (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_DEBUGGEOMETRIES057C9C60_H
#define TLG_GAME_DEBUGGEOMETRIES057C9C60_H

#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived names: the "DebugGeometry" objects in use, counted references
 * under the array's lock (made by FUN_001bd010, given up by FUN_001fb830) */
struct DebugGeometries057c9c60 : Array01343a80<AtomicRef0045c470<Object016a76f8>> {
    /* the reference appended unless the list has it */
    void addOnce(const AtomicRef0045c470<Object016a76f8> &geometry) /* derived name */
    {
        if (!contains(geometry))
            new (append()) AtomicRef0045c470<Object016a76f8>(geometry.get());
    }
};

/* made by FUN_001bd010 (0x1bda1e to 0x1bda64) */
extern DebugGeometries057c9c60 *D_57c9c60;

/* derived name: the node "_debug_geometry_world" the geometries without a
 * parent go under (func_00205d80.cpp; leaf_002054d0.cpp reads it), made by
 * FUN_001bd010 under the game's world (0x1bdab2, 0x1bdbb0) */
extern AtomicRef0045c470<Object016b9108> D_57c9c80;

#endif
