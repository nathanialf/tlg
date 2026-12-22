/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gui00c67ff0.h"

/* FUN_00c67250: called by FUN_00c36a80 for the two GUIs it deletes */
Gui00c67ff0::~Gui00c67ff0() {}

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
