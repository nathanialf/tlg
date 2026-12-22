/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* slot 14 of the graph (tlg_game_object016c7948.h): an edge added to it:
 * named "<graph's name>_Edge_<the edge count>" (FUN_00cbc2d0, the name of
 * the formatted text), handed to FUN_00c55dd0 with the graph's parent and a
 * reference to it appended to PathEdge (FUN_00351760, an empty reference for
 * null). Answers the edge's name's text. Its callers are not traced. */
const char *Object016c7948::slot14(Object016aeab0 *edge)
{
    String01331840 text("%s_Edge_%d", name.string(), edgeCount());
    FUN_00cbc2d0(D_5945a38, edge, Name(text));
    FUN_00c55dd0(edge, parent, 0);
    PathEdge.push(Ref00503fb0<Object016aeab0>(edge));
    return edge->name.string();
}
