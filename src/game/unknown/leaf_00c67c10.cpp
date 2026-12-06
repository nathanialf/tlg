/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an element of a layer's arrays; FUN_00c67ff0 appends
 * 64-byte ones to the array at +0x18 (`shl eax, 6`, the step 0x10000);
 * what they hold is not traced here */
struct Quad00c67c10 { /* derived name */
    u8 unknown0[0x40];
};

/* derived names: one layer of a GUI's frame (0x90 bytes, aligned as its
 * vectors are): three arrays from +0x0, each with its lock at +0x14 (made
 * free after the owner's index, in its own store: 0xc67d38, 0xc67d71,
 * 0xc67da5), the two objects drawn at +0x48 and +0x50 as counted references
 * set by compare-and-swap (the argument compared first: 0xc67e44), two vectors at +0x60 and +0x70, a name at
 * +0x80 and the blend mode at +0x84 (leaf_00e70e10.cpp: 0 blend, 1 add, 2
 * subtract). The element types of the arrays at +0x0 and +0x30 are not
 * traced: FUN_00c67c10 only empties them. */
struct Layer00c67c10 {                         /* derived name */
    Array01343a80<Quad00c67c10> unknown0;      /* +0x0 */
    Array01343a80<Quad00c67c10> quads;         /* +0x18 */
    Array01343a80<Quad00c67c10> unknown30;     /* +0x30 */
    AtomicRef0045c470<Counted00c14bc0> first;  /* +0x48 */
    AtomicRef0045c470<Counted00c14bc0> second; /* +0x50 */
    Float4A third;                             /* +0x60 */
    Float4A fourth;                            /* +0x70 */
    Name name;                                 /* +0x80 */
    int blendMode;                             /* +0x84 */
};

/* derived names: a GUI: its layers from +0x0, the last one appended at
 * +0x18, which FUN_00c67ff0 draws into (leaf_00e71080.cpp, leaf_00e70e10.cpp) */
class Gui00c67ff0 /* derived name */
{
  public:
    Array05943280<Layer00c67c10> layers; /* +0x0 */
    Layer00c67c10 *current;              /* +0x18 */
};

/* derived names: a layer appended to the GUI and made the current one: its
 * name, its two objects and its two vectors from the arguments, the blend
 * mode 0 and its arrays empty */
// NONMATCHING: 979 bytes against 947 in a mini with leaf_0139e0d0.cpp (currentHeapIndex), round 1188C, 5 compiles:
// the growth's owner lookup keeps its null arm in the base (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx,
// 0xa; jne`), folded here: the open split of cookbook 20820 (tlg_game_block.h's reallocateOwnedBlock); the rest
// (the arrays with their locks, the references set argument first) is the base's but the spill slots that follow
void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth) /* derived name */
{
    Layer00c67c10 *layer = new (gui->layers.append()) Layer00c67c10;
    layer->name = name;
    layer->first.set(first);
    layer->second.set(second);
    layer->third = third;
    layer->fourth = fourth;
    layer->blendMode = 0;
    layer->unknown0.removeAll();
    layer->quads.removeAll();
    layer->unknown30.removeAll();
    gui->current = layer;
}
