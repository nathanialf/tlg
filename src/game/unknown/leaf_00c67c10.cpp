/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an element of a layer's arrays, a rectangle drawn: the
 * four corners (the top left, the top right, the bottom right and the
 * bottom left, x then y), the texture's coordinates and the colour;
 * FUN_00c67ff0 appends 64-byte ones to the array at +0x18 (`shl eax, 6`,
 * the step 0x10000), aligned to 16 bytes (the block's alignment 0x10) */
struct Quad00c67c10 {   /* derived name */
    Float4A corners[2]; /* +0x0 */
    Float4A uv;         /* +0x20: the top left's u and v, then the bottom right's */
    unsigned colour;    /* +0x30 */
};

/* derived names: one layer of a GUI's frame (0x90 bytes, aligned as its
 * vectors are): three arrays from +0x0, each with its lock at +0x14 (made
 * free after the owner's index, in its own store: 0xc67d38, 0xc67d71,
 * 0xc67da5), the two objects drawn, an array at +0x48 of counted references
 * set by compare-and-swap (the argument compared first: 0xc67e44), two vectors at +0x60 and +0x70, a name at
 * +0x80 and the blend mode at +0x84 (leaf_00e70e10.cpp: 0 blend, 1 add, 2
 * subtract). The element types of the arrays at +0x0 and +0x30 are not
 * traced: FUN_00c67c10 only empties them. */
struct Layer00c67c10 {                             /* derived name */
    Array01343a80<Quad00c67c10> unknown0;          /* +0x0 */
    Array01343a80<Quad00c67c10> quads;             /* +0x18 */
    Array01343a80<Quad00c67c10> unknown30;         /* +0x30 */
    AtomicRef0045c470<Counted00c14bc0> objects[2]; /* +0x48 */
    Float4A third;                                 /* +0x60 */
    Float4A fourth;                                /* +0x70 */
    Name name;                                     /* +0x80 */
    int blendMode;                                 /* +0x84 */
};

/* derived names: a GUI: its layers from +0x0, the last one appended at
 * +0x18, which FUN_00c67ff0 draws into (leaf_00e71080.cpp, leaf_00e70e10.cpp) */
class Gui00c67ff0 /* derived name */
{
  public:
    Array05943280<Layer00c67c10> layers; /* +0x0 */
    Layer00c67c10 *current;              /* +0x18 */
    u8 unknown20[0x4];
    int quadCount; /* +0x24: raised for each rectangle drawn, derived name */
};

/* derived names: a layer appended to the GUI and made the current one: its
 * name, its two objects and its two vectors from the arguments, the blend
 * mode 0 and its arrays empty */
// The two objects are an array: its constructor's loop becomes one 16-byte clear placed before the
// name's store of 0 (0xc67db6, then 0xc67dbd), where two separate members' stores merge after it.
void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth) /* derived name */
{
    Layer00c67c10 *layer = new (gui->layers.appendOwned()) Layer00c67c10;
    layer->name = name;
    layer->objects[0].set(first);
    layer->objects[1].set(second);
    layer->third = third;
    layer->fourth = fourth;
    layer->blendMode = 0;
    layer->unknown0.removeAll();
    layer->quads.removeAll();
    layer->unknown30.removeAll();
    gui->current = layer;
}

/* derived names: a rectangle drawn into the current layer, if there is one:
 * a width or a height that is not 0 or more (`vucomiss xmm2, xmm8; jae`)
 * is the first object's image's (Object00d6eeb0::pixelWidth(), converted
 * from unsigned), then the rectangle appended to the layer's array at +0x18
 * (the plain growth) and the GUI's count raised */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1) /* derived name */
{
    Layer00c67c10 *layer = gui->current;
    if (!layer)
        return;
    if (!(width >= 0.0f))
        width = static_cast<Object00d6eeb0 *>(layer->objects[0].get())->pixelWidth();
    if (!(height >= 0.0f))
        height = static_cast<Object00d6eeb0 *>(layer->objects[0].get())->pixelHeight();
    Quad00c67c10 *quad = layer->quads.append();
    const float right = x + width;
    const float bottom = y + height;
    quad->corners[0].x = x;
    quad->corners[0].y = y;
    quad->corners[0].z = right;
    quad->corners[0].w = y;
    quad->corners[1].x = right;
    quad->corners[1].y = bottom;
    quad->corners[1].z = x;
    quad->corners[1].w = bottom;
    quad->uv.x = u0;
    quad->uv.y = v0;
    quad->uv.z = u1;
    quad->uv.w = v1;
    quad->colour = colour;
    ++gui->quadCount;
}
