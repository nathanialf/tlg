/* src/include/tlg_game_object0136f730.h: the object slots 6 and 9 of the
 * vtables at 0x16cbf68 and 0x16cbf30 are given, and the nodes it copies
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0136F730_H
#define TLG_GAME_OBJECT0136F730_H

#include "tlg_game_node.h"

class Object016b85e0; /* tlg_game_object016b85e0.h */
class Node00811730;

/* derived names: the part at +0x40 of a node: the counted reference to the
 * node's child at +0x58. The rest is not traced. */
struct Part00811730 { /* derived name */
    u8 unknown0[0x58];
    AtomicRef0045c470<Node00811730> child58; /* +0x58 */
};

/* derived names: a node FUN_00811730 copies: its part at +0x40, an int at
 * +0x168 cleared when its child is replaced and one at +0x1e4 that
 * FUN_008113a0 sets to 1 on the node it puts in place of another. The rest
 * is not traced. */
class Node00811730 : public Object016b9108 /* derived name */
{
  public:
    Node00811730 *child() const /* derived name */
    {
        return part40 ? part40->child58.get() : 0;
    }

    void setChild(Node00811730 *child) /* derived name */
    {
        if (part40) {
            part40->child58.set(child);
            unknown168 = 0;
        }
    }

    u8 unknown24[0x1c];
    Part00811730 *part40; /* +0x40 */
    u8 unknown48[0x120];
    int unknown168; /* +0x168 */
    u8 unknown16c[0x78];
    int unknown1e4; /* +0x1e4 */
};

/* derived names: four sources at +0x38, the four copies FUN_00811730 makes
 * of them at +0x58 and the four originals it keeps at +0x78, counted
 * references another thread may replace (FUN_0136f5a0 empties each pair by
 * compare-and-swap), and the scene node at +0x28 handed to FUN_008113a0 with
 * each pair; the class is not traced */
struct Object0136f730 /* derived name */
{
    u8 unknown0[0x28];
    Object016b85e0 *node28; /* +0x28 */
    u8 unknown30[0x8];
    Node00811730 *source38[4];                 /* +0x38 */
    AtomicRef0045c470<Node00811730> copy58[4]; /* +0x58 */
    AtomicRef0045c470<Node00811730> kept78[4]; /* +0x78 */
};

/* every part of the renderables under the node, the node itself first, its
 * children after, that shows `from` made to show `to` (leaf_008113a0.cpp) */
void FUN_008113a0(Object016b85e0 *node, Node00811730 *from, Node00811730 *to); /* derived name */

#endif
