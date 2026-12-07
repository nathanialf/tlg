/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_value00c36880.h"

extern Type00503fb0 *D_5989e80; /* derived name: the nodes' type (leaf_00969e90.cpp) */

extern const char D_15b6c88[23]; /* "system/textures/%s_tex" */

/* derived name: the texture node of the registry under "system/textures/
 * <name>_tex" put in the reference, a new one when the name is taken (mode
 * 1); the registry is read before the path is formatted, the type after
 * (0xd42efb, 0xd42f56), and the name is dropped after the exchange */
static void makeTexture(AtomicRef0045c470<Object016b9108> &texture, Object05945a38 *owner,
                        const char *name)
{
    String01331840 path;
    FUN_01331840(&path, D_15b6c88, name);
    Name textureName(path);
    texture.set(static_cast<Texture00d42e00 *>(FUN_00cbc5a0(owner, D_5989e80, textureName, 1)));
}

/* derived name: the object's mode, sizes and reference set; unless the mode
 * is 4, the texture node named after the object made (mode 1: a new one
 * when the name is taken) and set up over it */
/* in the module: the link knows FUN_00cbc5a0 only reads the name, so its
 * index stays in a register across the call */
void FUN_00d42e00(Value00c36880 *value, int mode, int width, int height, int unknown54,
                  AtomicRef0045c470<Object016b9108> reference)
{
    value->mode = mode;
    value->width = width;
    value->height = height;
    value->unknown54 = unknown54;
    value->reference = reference;
    if (mode == 4)
        return;
    makeTexture(value->texture, D_5945a38, value->name.string());
    Texture00d42e00 *texture = static_cast<Texture00d42e00 *>(value->texture.get());
    texture->owner = value;
    texture->unknown4c = 1;
    texture->unknown50 = 87;
    texture->unknown54 = 0;
    texture->unknown58 = 1;
    texture->unknown5c = 0;
    texture->unknown60 = 1;
    int *block = new int[8];
    texture->block = block;
    block[4] = value->width;
    block[5] = value->height;
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;
    texture->flags |= 6;
}
