/* src/include/tlg_game_node001b5840.h: a tree of nodes searched for the
 * name a key holds (FUN_001b5840) and the script function that searches it
 * (FUN_001b11d0) (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_NODE001B5840_H
#define TLG_GAME_NODE001B5840_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a node of a tree, a counted object (FUN_001b11d0 takes it
 * from a script argument of the type D_5939080 points to and pushes the
 * found one through FUN_00c89360), with an array of its children at +0x40
 * and its name's index at +0x210 (the scene node's places) */
class Node001b5840 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x1c];
    Array05943280<Node001b5840 *> children; /* +0x40 */
    u8 unknown58[0x1b8];
    int id; /* +0x210 */
};

/* derived names: the key of the search, the name it is given assigned to
 * it in the constructor's body (FUN_001b11d0: the name made from the
 * script's string first, then the key's empty name stored, the reference
 * raised only for a name that is not empty, Name::operator=, and the name
 * made released at once) */
struct Key001b5840 { /* derived name */

    explicit Key001b5840(const Name &name_)
    {
        name = name_;
    }

    Name name; /* +0x0 */
};

/* FUN_001b5840 (leaf_001b5840.cpp): the node whose name is the key's,
 * itself first, then each child's subtree in turn */
Node001b5840 *FUN_001b5840(const Key001b5840 *key, Node001b5840 *node); /* derived name */

#endif
