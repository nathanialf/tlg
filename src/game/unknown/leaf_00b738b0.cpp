/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b6bc8.h"

/* derived names: a GUI (leaf_00e71080.cpp's Gui00c67ff0); not traced here */
class Gui00c67ff0; /* derived name */

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

/* derived names: the screen the game object holds at +0xe8, its size in
 * pixels at +0x40 */
struct Screen00b738b0 { /* derived name */
    u8 unknown0[0x40];
    unsigned width;  /* +0x40 */
    unsigned height; /* +0x44 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
    u8 unknown94[0x54];
    Screen00b738b0 *screen; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;

/* derived name: the subtitle's texture drawn in states 4 to 6, its
 * rectangle given on a screen of 1920 by 1080 and scaled to the screen's
 * size, the texture appended to the current GUI first */
void Object016b6bc8::FUN_00b738b0()
{
    Object05938c40 *game = D_5938c40;
    const float width = game->screen->width;
    const float height = game->screen->height;
    const float scaleX = width * (1.0f / 1920.0f);
    const float scaleY = height * (1.0f / 1080.0f);
    if (system10.shown.unknown0 < 4 || system10.shown.unknown0 > 6 || !system10.unknown30.get())
        return;
    FUN_00c67c10(game->guis[game->currentGui], Name(), system10.unknown30.get(),
                 system10.unknown30.get(), Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    FUN_00c67ff0(D_5938c40->guis[D_5938c40->currentGui], system10.unknown38.packed,
                 scaleX * system10.unknown40, scaleY * system10.unknown44,
                 scaleX * system10.unknown48, scaleY * system10.unknown4c, 0.0f, 0.0f, 1.0f, 1.0f);
}
