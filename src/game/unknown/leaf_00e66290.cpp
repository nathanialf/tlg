/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"

/* derived names: the types of the three arguments: the owner of a list of
 * nodes, a node that keeps a ring (FUN_0057f430 searches the lists of each
 * node of that type) and a node */
extern Type00503fb0 *D_58b65c0;
extern Type00503fb0 *D_58b6e80;
extern Type00503fb0 *D_58b6970;

/* derived names: the object of the type at 0x58b65c0: its list of nodes at
 * +0x188 (FUN_00e66290) */
class Owner00e66290 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x164];
    NodeList583950 *list; /* +0x188 */
};

/* derived names: a script C function: with three arguments or more, the
 * third read as an owner of a list of nodes, the first as a node that keeps
 * a ring and the second as a node (each through FUN_00c8c290 into one
 * pointer; the owner must be there, the others may be nil); the ring node
 * looked up in the owner's list, and the node stored at the ring's next
 * index with no value beside it, as FUN_00c10210 stores a choice (nothing
 * when the ring is full). Returns 0 (no results). */
// NONMATCHING: 616 bytes against 628 in a mini with func_00503fb0.cpp: all but the search of the
// owner's list (LSR): the base counts the index less one from -1 (`mov edx, -1; lea edi, [rdx+1];
// add edx, 2`) and tests it against -1 for value(), this build counts the index from 0 (`xor ecx,
// ecx; inc ecx`) and decrements it after; the tail's `lea r8d, [rsi+1]` schedule follows. The
// same open class as leaf_0057f430.cpp's search. A plain search loop with valueAt() gives the same
// loop and the compare's operands reversed (round 985D).
int FUN_00e66290(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 3)
        return 0;
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 ownerReader(state, 2);
    FUN_00c8c290(&ownerReader, &read);
    if (!read || !isA(read, D_58b65c0))
        return 0;
    NodeList583950 *list = static_cast<Owner00e66290 *>(read)->list;
    ArgumentReader00c8c290 ringReader(state, 0);
    FUN_00c8c290(&ringReader, &read);
    Object016b9108 *ringNode = read;
    if (ringNode && !isA(ringNode, D_58b6e80))
        return 0;
    ArgumentReader00c8c290 nodeReader(state, 1);
    FUN_00c8c290(&nodeReader, &read);
    Node583950 *node = reinterpret_cast<Node583950 *>(read);
    if (read && !isA(read, D_58b6970))
        return 0;
    if (!list || !list->count)
        return 0;
    NodeCursor583950 cursor(list);
    if (!cursor.select(ringNode))
        return 0;
    WalkRing583950 *ring = reinterpret_cast<WalkRing583950 *>(cursor.value());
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
