/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the screen's size in pixels at +0x40 */
struct Screen05938c40 { /* derived name */
    u8 unknown0[0x40];
    unsigned width;  /* +0x40 */
    unsigned height; /* +0x44 */
};

/* derived names: what draws the GUI: the lists of one frame from +0x78,
 * the current one chosen by the index at +0x90 (leaf_00e70cc0.cpp,
 * leaf_00e71080.cpp), the screen at +0xe8 */
class Gui00c67ff0; /* derived name */

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */

struct Object05938c40 { /* derived name */

    /* derived name: a picture appended to the current GUI with no name and no offsets (as
     * leaf_00b1a340.cpp's): the picture is read (0x8a997e) ahead of the GUI's index (0x8a9993) */
    void append(Object016b9108 *picture)
    {
        FUN_00c67c10(guis[currentGui], Name(), picture, picture, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                     Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
    u8 unknown94[0x54];
    Screen05938c40 *screen; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: draws with the GUI (leaf_00e71080.cpp) */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

/* derived names: the owner of a picture at +0xf0 */
struct Owner008a9930 { /* derived name */
    u8 unknown0[0xf0];
    Object00d6eeb0 *picture; /* +0xf0 */

    void draw(float opacity); /* derived name */
};

/* derived names: the picture added to the current list, then drawn in the
 * middle of the screen at its size in pixels of a 1920 by 1080 screen,
 * white with the opacity as its alpha */
void Owner008a9930::draw(float opacity)
{
    const float scaleX = D_5938c40->screen->width / 1920.0f;
    const float scaleY = D_5938c40->screen->height / 1080.0f;
    D_5938c40->append(picture);
    Gui00c67ff0 *gui = D_5938c40->guis[D_5938c40->currentGui];
    const float width = picture->pixelWidth();
    const float left = (960.0f - width * 0.5f) * scaleX;
    const float height = picture->pixelHeight();
    const float top = (540.0f - height * 0.5f) * scaleY;
    const float right = width * scaleX;
    const float bottom = height * scaleY;
    FUN_00c67ff0(gui, static_cast<int>(opacity * 255.0f) << 24 | 0xffffff, left, top, right, bottom,
                 0.0f, 0.0f, 1.0f, 1.0f);
}
