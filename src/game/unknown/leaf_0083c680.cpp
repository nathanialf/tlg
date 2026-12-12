/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the records FUN_00c57870 finds in a node for the key at
 * 0x59473c8, one over the reference's class (the new pointer compared
 * first after the exchange); not traced */
struct Record0083c680 : Object016b85e0 /* derived name */
{};

extern const Type00503fb0 *D_59473c8; /* derived name: the type the records are looked up by */

/* derived name: every record for the key in the node and its children,
 * depth first, each in turn put in the reference (so the last one stays);
 * the one int is the records' cursor, then the children's index (its
 * address taken: `lea rdx, [rbp-0x34]`, the index read back from it) */
/* the found child is the node class's: handing it to the reference as the
 * root class keeps the set's own null test of it (`test rcx, rcx` after the
 * exchange) */
void FUN_0083c680(Object016b85e0 *node, AtomicRef0045c470<Object016b9108> *found) /* derived name */
{
    int i = 0;
    while (Record0083c680 *record =
               static_cast<Record0083c680 *>(FUN_00c57870(node, D_59473c8, &i)))
        found->set(record);
    for (i = 0; unsigned(i) < node->children.size(); i++)
        FUN_0083c680(node->childAt(i), found);
}
