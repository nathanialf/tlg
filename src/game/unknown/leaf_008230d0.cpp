/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: a new node put in the graph at a point (the class:
 * tlg_game_object016c7948.h): the number starts at the count of the nodes
 * and goes down by one while this thread may use an object of the name made
 * with it (0x823130 to 0x8231ff); called by FUN_00358670 and FUN_008271e0 */
const char *Object016c7948::FUN_008230d0(const Float4A *point)
{
    String01331840 text;
    text.length = 0;
    text.text[0] = 0;
    text.text[sizeof(text.text) - 1] = 0;
    int number = nodeCount();
    do
        FUN_00317070(&text, "%s_Node_%d", name.string(), number--);
    while (usableNamed(Name(text)));
    Object016aea40 *node = static_cast<Object016aea40 *>(
        FUN_00cbc5a0(D_5945a38, nodeType, Name(Name::intern(text.text)), 0));
    FUN_00c55dd0(node, parent, 0);
    PathNode.push(Ref00503fb0<Object016aea40>(node));
    FUN_00c57c10(node, point);
    return node->name.string();
}

/* slot 13 (0x823580): a new edge between two nodes of one parent, the ends
 * put in before it goes under the parent; the empty text for two parents */
const char *Object016c7948::slot13(Object016aea40 *from, Object016aea40 *to)
{
    if (from->parent != to->parent)
        return "";
    String01331840 text;
    text.length = 0;
    text.text[0] = 0;
    text.text[sizeof(text.text) - 1] = 0;
    int number = edgeCount();
    do
        FUN_00317070(&text, "%s_Edge_%d", name.string(), number--);
    while (usableNamed(Name(text)));
    Object016aeab0 *edge = static_cast<Object016aeab0 *>(
        FUN_00cbc5a0(D_5945a38, edgeType, Name(Name::intern(text.text)), 0));
    edge->join(from, to);
    FUN_00c55dd0(edge, parent, 0);
    PathEdge.push(Ref00503fb0<Object016aeab0>(edge));
    return edge->name.string();
}
