/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_node00822b10.h"

/* derived names: an edge of the graph, a node whose ends are the vertices
 * at +0x238 and +0x240 */
class Edge008233b0 : public Object016b85e0 /* derived name */
{
  public:
    Object016b9108 *from238; /* +0x238 */
    Object016b9108 *to240;   /* +0x240 */
};

/* derived names: the vertex of the graph (the array at +0x258) whose name
 * is the string's taken out, every edge (the array at +0x270) that ends at
 * it removed first, the last first, through slot 15; whether there was one.
 * Called by FUN_00359990 and FUN_008271e0 with a name's string. */
int FUN_008233b0(Node00822b10 *graph, const char *string) /* derived name */
{
    Name name(Name::intern(string));
    int removed = 0;
    for (unsigned i = 0; i < graph->references258.size(); ++i) {
        Object016b9108 *vertex = graph->references258.at(i).get();
        if (vertex->name == name) {
            for (int j = graph->references270.size() - 1; j >= 0; --j) {
                Edge008233b0 *edge = static_cast<Edge008233b0 *>(
                    static_cast<Object016b85e0 *>(graph->references270.at(j).get()));
                if (edge->from238 == vertex || edge->to240 == vertex)
                    graph->removeEdge(j);
            }
            graph->references258.removeAt(i);
            removed = 1;
            break;
        }
    }
    return removed;
}
