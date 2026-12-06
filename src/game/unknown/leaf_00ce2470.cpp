/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: a node of a tree of counted objects: two pointers at +0x28
 * and +0x30 (either set, the node is passed over), its kind at +0xb0 and
 * its children's references at +0xc8 */
struct Node00ce2470 : Object016b9108 {                 /* derived name */
    void *unknown28;                                   /* +0x28 */
    void *unknown30;                                   /* +0x30 */
    u8 unknown38[0xb0 - 0x38];                         /* not traced */
    int kind;                                          /* +0xb0 */
    u8 unknownb4[0xc8 - 0xb4];                         /* not traced */
    Array05943280<Ref00503fb0<Node00ce2470>> children; /* +0xc8 */
};

/* derived names: what FUN_013b0c60 takes an object into (a counted
 * reference to it held there); 0x38 bytes as far as the collector's two
 * lie apart */
struct Queue013b0c60 { /* derived name */
    u8 unknown0[0x38];
};

void FUN_013b0c60(Queue013b0c60 *queue, Object016b9108 *object); /* derived name; not traced */

struct Collector00ce2470 { /* derived name */
    u8 unknown0[0x110];
    Queue013b0c60 queue110; /* +0x110 */
    Queue013b0c60 queue148; /* +0x148 */
};

/* derived names: a node with neither pointer set is taken into the queue at
 * +0x148 when it is of kind 7, with each of its children after it (their
 * count read once), into the one at +0x110 otherwise */
void FUN_00ce2470(Collector00ce2470 *collector, const Ref00503fb0<Node00ce2470> &node)
{
    if (node.get()->unknown28 || node.get()->unknown30)
        return;
    if (node.get()->kind != 7) {
        FUN_013b0c60(&collector->queue110, node.get());
        return;
    }
    FUN_013b0c60(&collector->queue148, node.get());
    Node00ce2470 *parent = node.get();
    const unsigned count = parent->children.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_00ce2470(collector, parent->children.at(i));
}
