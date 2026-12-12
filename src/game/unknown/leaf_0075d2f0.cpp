/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object counted by the references an array holds
 * (leaf_0081a930.cpp's) */
class Counted00751ca0 : public Object016b9108 /* derived name */
{
};

void FUN_00751ca0(Array05943280<Ref00503fb0<Counted00751ca0>> *array,
                  const Ref00503fb0<Counted00751ca0> &value); /* derived name */

extern Type00503fb0 *D_581b510; /* derived name: the component's type (leaf_00a2f810.cpp) */

/* derived names: the component of the type D_581b510 points to, as far as
 * FUN_0075d2f0 reads it: its key at +0x54 */
struct Component0075d2f0 : public Counted00751ca0 { /* derived name */
    u8 unknown24[0x30];
    int key54; /* +0x54 */
};

/* derived names: in the tree under `node`, each node's first component of
 * the type D_581b510 points to whose key is `key` appended to `found` (a
 * reference to it); the children are walked under the world's reader lock */
// NONMATCHING: 629 bytes for 640 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp (round 1342C,
// 3 compiles): the search written with its first call apart (the base's peeled first scan from index 0,
// its drop folded, `lock dec [r14+0x30]`, the later ones through the saved address) gives the base's
// blocks; left: register assignment (the key kept in r12 in the base, spilled here; the node moved to rbx
// before the lock call) and the 11 bytes that follow from it. Next: the key's live range (a reference
// read in the loop and after it, against a value read once)
void FUN_0075d2f0(Object016b85e0 *node, const int &key,
                  Array05943280<Ref00503fb0<Counted00751ca0>> *found) /* derived name */
{
    if (node) {
        unsigned next = 0;
        Component00503fb0 *component = node->nextComponent(D_581b510, next);
        while (component) {
            Component0075d2f0 *keyed =
                static_cast<Component0075d2f0 *>(static_cast<Object016b9108 *>(component));
            if (keyed->key54 == key) {
                FUN_00751ca0(found, Ref00503fb0<Counted00751ca0>(keyed));
                break;
            }
            component = node->nextComponent(D_581b510, next);
        }
    }
    D_5938c40->world->lockRead();
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_0075d2f0(node->childAt(i), key, found);
    D_5938c40->world->unlockRead();
}
