/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"

/* derived names: the types of the two arguments (leaf_005f2910.cpp): the
 * owner of a list of nodes and a node that keeps a ring */
extern Type00503fb0 *D_58b65c0;
extern Type00503fb0 *D_58b6e80;

/* derived names: the owner (of the type at 0x58b65c0), as leaf_005f2910.cpp
 * reads it: two fields that must be set and its list of nodes at +0x188 */
class Owner005f2680 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x3c];
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
    u8 unknown70[0x118];
    NodeList583950 *list; /* +0x188 */
};

/* the script C function "AnimationGetActiveStates" (FUN_001bd010 registers
 * it): the first argument read as the owner of a list of nodes and the
 * second as a node that keeps a ring, each of its type; the ring node
 * searched in the owner's list (FUN_0057f430), and the nodes the ring holds
 * from its first index to its last returned as an array (a table keyed 1 to
 * n); an empty table when the walk has reached the last index. Returns 1,
 * or 0 when an argument or the ring is missing. */
int FUN_005f2680(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 ownerReader(state);
    FUN_00c8c290(&ownerReader, &object);
    if (!object || !object->isKindOf(D_58b65c0))
        return 0;
    Owner005f2680 *owner = static_cast<Owner005f2680 *>(object);
    Object016b9108 *ringNode = 0;
    ArgumentReader00c8c290 ringReader(state, 1);
    FUN_00c8c290(&ringReader, &ringNode);
    if (!ringNode || !ringNode->isKindOf(D_58b6e80))
        return 0;
    Found0057f430 found = {};
    if (!owner || !owner->unknown60 || !owner->unknown68)
        return 0;
    FUN_0057f430(&found, owner->list, ringNode);
    WalkRing583950 *ring = reinterpret_cast<WalkRing583950 *>(found.value);
    if (!ring)
        return 0;
    const unsigned last = ring->last;
    if (ring->walked == last) {
        FUN_00d91880(state, 0, 0);
        return 1;
    }
    const unsigned first = ring->first;
    const unsigned end = last + 1;
    Node583950 *nodes[16];
    Node583950 **out = nodes;
    for (unsigned i = first; i < end; ++i)
        *out++ = ring->nodes[i & 15];
    FUN_00d91880(state, 0, 0);
    const int count = end - first;
    for (int i = 0; i != count; ++i) {
        pushNumber(state, i + 1);
        FUN_00c89360(state, reinterpret_cast<Object016b9108 *>(nodes[i]));
        setTable(state);
    }
    return 1;
}
