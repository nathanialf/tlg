/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b9108.h"

/* derived names: a GUI (leaf_00e71080.cpp's Gui00c67ff0, the list
 * leaf_00e70cc0.cpp's FUN_00c67c10 appends to); not traced further */
class Gui00c67ff0; /* derived name */

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

struct Object05938c40 { /* derived name */

    /* derived name: a picture appended to the current GUI with no name and no offsets: the
     * global record is read, then the picture, then the GUI's index (0xb1a371, 0xb1a378,
     * 0xb1a37c), then the empty name and the zeros are made (0xb1a38a); the same call with the
     * picture read first at 0x8a997e */
    void append(Object016b9108 *picture)
    {
        FUN_00c67c10(guis[currentGui], Name(), picture, picture, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                     Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
};

extern Object05938c40 *D_5938c40;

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
    Object00d6eeb0 *texture; /* +0x48 */
};

struct Scale00b1a340 { /* derived name */
    float x, y;
};

/* derived name: the sprite drawn at its position times the scale, at its
 * texture's size times the scale, the node appended to the current GUI
 * first */
void FUN_00b1a340(Sprite00b1a340 *sprite, const Scale00b1a340 &scale) /* derived name */
{
    D_5938c40->append(sprite->texture);
    Gui00c67ff0 *gui = D_5938c40->guis[D_5938c40->currentGui];
    FUN_00c67ff0(gui, sprite->colour, scale.x * sprite->x, scale.y * sprite->y,
                 sprite->texture->pixelWidth() * scale.x, sprite->texture->pixelHeight() * scale.y,
                 sprite->u0, sprite->v0, sprite->u1, sprite->v1);
}
