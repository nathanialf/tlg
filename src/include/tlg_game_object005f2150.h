/* An object with a list of nodes, as the script functions read it */
#ifndef TLG_GAME_OBJECT005F2150_H
#define TLG_GAME_OBJECT005F2150_H

#include "tlg_device_thunk.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object the first argument names, as this function
 * reads it: two fields that must be set and the list of nodes at +0x188
 * the node is searched in */
class Object005f2150 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x3c];
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
    u8 unknown70[0x118];
    NodeList583950 *nodes; /* +0x188 */
};

/* derived name: a node's value and state byte in the object's list; both
 * null when either is missing or one of the two fields is not set
 * (leaf_0057f430.cpp) */
void nodeState(Found0057f430 *found, Object005f2150 *owner, void *node);

#endif
