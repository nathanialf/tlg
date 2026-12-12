/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a texture: its width and height in pixels at +0x10 */
struct Texture008a9930 { /* derived name */
    u8 unknown0[0x10];
    unsigned width;  /* +0x10 */
    unsigned height; /* +0x14 */
};

/* derived names: a picture drawn on the screen: its texture at +0x68, and
 * its own width and height at +0x84 for one without a texture */
struct Picture008a9930 : public Object016b9108 { /* derived name */
    u8 unknown24[0x44];
    Texture008a9930 *texture; /* +0x68 */
    u8 unknown70[0x14];
    unsigned width;  /* +0x84 */
    unsigned height; /* +0x88 */

    const unsigned &pixelWidth() const /* derived name */
    {
        return texture ? texture->width : width;
    }

    const unsigned &pixelHeight() const /* derived name */
    {
        return texture ? texture->height : height;
    }
};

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

struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
    u8 unknown94[0x54];
    Screen05938c40 *screen; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: appends an entry with a name, two objects and two vectors
 * to a list (leaf_00e70cc0.cpp) */
void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */

/* derived names: draws with the GUI (leaf_00e71080.cpp) */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

/* derived names: the owner of a picture at +0xf0 */
struct Owner008a9930 { /* derived name */
    u8 unknown0[0xf0];
    Picture008a9930 *picture; /* +0xf0 */

    void draw(float opacity); /* derived name */
};

/* derived names: the picture added to the current list, then drawn in the
 * middle of the screen at its size in pixels of a 1920 by 1080 screen,
 * white with the opacity as its alpha */
// NONMATCHING: 19/94 single-unit, 418 bytes against 369 (round 1183C): the empty Name's release after
// FUN_00c67c10 stays while that callee is not in the module (cookbook 2082, 6722). With its draft
// (leaf_00c67c10.cpp) in a mini: 45/82, 370 bytes against 369 (round 1773E, two compiles): the geometry worked out
// in locals before the call and the colour in the call (the base converts the colour after the products), the gui
// read before the picture's size (the base reads the global, then the picture, 0x8a99c8). Left: the picture's
// pointer is loaded before the opacity's spill in the base (0x8a997e, the first call's arguments); the two
// selects of the size's addresses are `cmovne rdx, rsi; cmove rax, rcx` in the base (0x8a9a27) and `cmove rsi,
// rdx; cmovne r8, rcx` here (FUN_00e71790's residue: the two-address pass's commute), the picture in r8 for rcx.
void Owner008a9930::draw(float opacity)
{
    const float scaleX = D_5938c40->screen->width / 1920.0f;
    const float scaleY = D_5938c40->screen->height / 1080.0f;
    FUN_00c67c10(D_5938c40->guis[D_5938c40->currentGui], Name(), picture, picture,
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f), Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    Gui00c67ff0 *gui = D_5938c40->guis[D_5938c40->currentGui];
    const float width = picture->pixelWidth();
    const float height = picture->pixelHeight();
    const float left = (960.0f - width * 0.5f) * scaleX;
    const float top = (540.0f - height * 0.5f) * scaleY;
    const float right = width * scaleX;
    const float bottom = height * scaleY;
    FUN_00c67ff0(gui, static_cast<int>(opacity * 255.0f) << 24 | 0xffffff, left, top, right, bottom,
                 0.0f, 0.0f, 1.0f, 1.0f);
}
