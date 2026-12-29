/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"

/* derived names: the types of the three arguments (leaf_00e66290.cpp): a
 * node that keeps a ring, a node and the owner of a list of nodes */
extern Type00503fb0 *D_58b6e80;
extern Type00503fb0 *D_58b6970;
extern Type00503fb0 *D_58b65c0;

/* derived names: the owner (of the type at 0x58b65c0), as this function
 * reads it: two fields that must be set and its list of nodes at +0x188
 * (leaf_005f2150.cpp's Object005f2150) */
class Owner005f2910 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x3c];
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
    u8 unknown70[0x118];
    NodeList583950 *list; /* +0x188 */
};

/* derived names: a script C function: the first argument read as a node
 * that keeps a ring, the second as a node and the third as the owner of a
 * list of nodes, each of its type; the ring node searched in the owner's
 * list (FUN_0057f430), and the node stored at the ring's next index with no
 * value beside it, as FUN_00c10210 stores a choice (nothing when the ring
 * is full). Returns 0 (no results). */
// NONMATCHING: 137/141, 627 bytes as the base, in a mini with func_00503fb0.cpp (single-unit the walks
// stay calls): the ring's tail only, the base computes `lea edi, [rsi+1]` (the walked index plus one,
// in the mask's freed register) before the 16-bit mask's store, this build stores the mask first and
// reuses ecx; the tail class of leaf_00e66290.cpp and leaf_00c10210.cpp (round 1075D, 3 compiles)
// Round 2998D (r878): the next index named ahead of the mask gives 132 of 141 (its `lea` stands at 0x5f2b16).
int FUN_005f2910(lua_State *state) /* derived name */
{
    Object016b9108 *first = 0;
    ArgumentReader00c8c290 ringReader(state);
    FUN_00c8c290(&ringReader, &first);
    if (!first || !first->isKindOf(D_58b6e80))
        return 0;
    Object016b9108 *ringNode = first;
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 nodeReader(state, 1);
    FUN_00c8c290(&nodeReader, &read);
    if (!read || !read->isKindOf(D_58b6970))
        return 0;
    Node583950 *node = reinterpret_cast<Node583950 *>(read);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 ownerReader(state, 2);
    FUN_00c8c290(&ownerReader, &object);
    if (!object || !object->isKindOf(D_58b65c0))
        return 0;
    Owner005f2910 *owner = static_cast<Owner005f2910 *>(object);
    Found0057f430 found = {};
    if (!owner->unknown60 || !owner->unknown68)
        return 0;
    FUN_0057f430(&found, owner->list, ringNode);
    WalkRing583950 *ring = reinterpret_cast<WalkRing583950 *>(found.value);
    if (!ring)
        return 0;
    const unsigned next = ring->last + 1;
    if (next - ring->first > 15)
        return 0;
    const unsigned at = ring->walked;
    ring->nodes[at & 15] = node;
    ring->values[at & 15] = 0;
    ring->unknown1d4 &= ~(1 << (at & 15));
    ring->walked = at + 1;
    ring->unknown1c8 = next < at ? next : at;
    if (node->flags84 & 1)
        ring->unknown1cc = at;
    return 0;
}
