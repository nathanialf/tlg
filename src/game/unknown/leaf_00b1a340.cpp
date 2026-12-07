/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: a GUI (leaf_00e71080.cpp's Gui00c67ff0, the list
 * leaf_00e70cc0.cpp's FUN_00c67c10 appends to); not traced further */
class Gui00c67ff0; /* derived name */

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the image of a texture node, its size at +0x10 */
struct Image00b1a340 { /* derived name */
    u8 unknown0[0x10];
    unsigned width;  /* +0x10 */
    unsigned height; /* +0x14 */
};

/* derived names: a texture: its image at +0x68 and, without one, its own
 * size at +0x84 */
struct Texture00b1a340 : Object016b9108 { /* derived name */
    u8 unknown24[0x68 - 0x24];
    Image00b1a340 *image; /* +0x68 */
    u8 unknown70[0x14];
    unsigned width;  /* +0x84 */
    unsigned height; /* +0x88 */
};

/* derived names: a sprite drawn by FUN_00875ee0: its position at +0x20,
 * its texture coordinates from +0x28, its colour at +0x3c, its texture
 * at +0x48 */
struct Sprite00b1a340 { /* derived name */
    u8 unknown0[0x20];
    float x;  /* +0x20 */
    float y;  /* +0x24 */
    float u0; /* +0x28 */
    float v0; /* +0x2c */
    float u1; /* +0x30 */
    float v1; /* +0x34 */
    u8 unknown38[4];
    unsigned colour; /* +0x3c */
    u8 unknown40[8];
    Texture00b1a340 *texture; /* +0x48 */
};

struct Scale00b1a340 { /* derived name */
    float x, y;
};

/* derived name: the sprite drawn at its position times the scale, at its
 * texture's size times the scale, the node appended to the current GUI
 * first */
// NONMATCHING: single-unit the empty Name's release after FUN_00c67c10 stays (the base has none:
// the callee's body in the module makes its const Name & read only, cookbook 3645). In a mini with
// leaf_00c67c10.cpp and leaf_0139e0d0.cpp (round 1250D) the release is gone: 252 bytes for 253, 31/63
// by position; left the schedule around both calls (the base reads the texture between the game's
// pointer and the gui's index before the first call, and the game's pointer before the texture
// after it; the build the other way round).
void FUN_00b1a340(Sprite00b1a340 *sprite, const Scale00b1a340 &scale) /* derived name */
{
    Gui00c67ff0 *gui = D_5938c40->guis[D_5938c40->currentGui];
    FUN_00c67c10(gui, Name(), sprite->texture, sprite->texture, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    Texture00b1a340 *texture = sprite->texture;
    Image00b1a340 *image = texture->image;
    const unsigned width = image ? image->width : texture->width;
    const unsigned height = image ? image->height : texture->height;
    FUN_00c67ff0(D_5938c40->guis[D_5938c40->currentGui], sprite->colour, scale.x * sprite->x,
                 scale.y * sprite->y, width * scale.x, height * scale.y, sprite->u0, sprite->v0,
                 sprite->u1, sprite->v1);
}
