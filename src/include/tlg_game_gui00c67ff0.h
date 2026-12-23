/* src/include/tlg_game_gui00c67ff0.h: the GUI the script functions GUI_*
 * draw into, its layers and their rectangles (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_GUI00C67FF0_H
#define TLG_GAME_GUI00C67FF0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_filebuffer00d45610.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record013a9af0.h"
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
 * traced: FUN_00c67c10 only empties them. Its destructor is a function of
 * its own (0x13a9c40, called by FUN_00c67250 and FUN_00d392f0). */
struct Layer00c67c10 { /* derived name */

    ~Layer00c67c10();

    Array01343a80<Quad00c67c10> unknown0;          /* +0x0 */
    Array01343a80<Quad00c67c10> quads;             /* +0x18 */
    Array01343a80<Quad00c67c10> unknown30;         /* +0x30 */
    AtomicRef0045c470<Counted00c14bc0> objects[2]; /* +0x48 */
    Float4A third;                                 /* +0x60 */
    Float4A fourth;                                /* +0x70 */
    Name name;                                     /* +0x80 */
    int blendMode;                                 /* +0x84 */
};

/* derived names: one character of the GUI's font (16 bytes; FUN_00e71790,
 * the script function "GUI_DrawText"): its rectangle in the font's
 * texture in pixels, and its placement */
struct Glyph00e71790 { /* derived name */
    u16 left;          /* +0x0 */
    u16 top;           /* +0x2 */
    u16 right;         /* +0x4 */
    u16 bottom;        /* +0x6 */
    s16 offset;        /* +0x8 */
    s16 width;         /* +0xa */
    s16 advance;       /* +0xc */
    u8 unknowne[0x2];
};

/* derived names: the GUI's font: its characters from the space (0x20) up,
 * after 16 bytes not traced (`[rax + rcx - 0x1f0]` with the character
 * times 16 at 0xe71a53); the array's extent is not traced */
struct Font00e71790 { /* derived name */
    u8 unknown0[0x10];
    Glyph00e71790 glyphs[96]; /* +0x10 */
};

/* derived names: a GUI: its layers from +0x0, the last one appended at
 * +0x18, which FUN_00c67ff0 draws into (leaf_00e71080.cpp, leaf_00e70e10.cpp).
 * FUN_00c67530 fills it (not written): the two objects at +0x30 and +0x38
 * (the second a GeometryBuffer named "_gameui_gbuf_%p"), the font's file and
 * its texture. FUN_00c68570 draws the records at +0x40 */
class Gui00c67ff0 /* derived name */
{
  public:
    /* in line twice in FUN_00c32940 (0xc32d01, 0xc32de3): the members, then
     * no layer and no rectangle */
    Gui00c67ff0()
    {
        current = 0;
        unknown20 = 0;
        quadCount = 0;
        unknown28 = 0;
    }

    /* FUN_00c67250: the members released, last first */
    ~Gui00c67ff0();

    Array01343a80<Layer00c67c10> layers; /* +0x0: its lock made free at 0xc32d2d */
    Layer00c67c10 *current;              /* +0x18 */
    int unknown20;                       /* +0x20: 0 from the constructor; not traced */
    int quadCount;                       /* +0x24: raised for each rectangle drawn, derived name */
    int unknown28;                       /* +0x28: 0 from the constructor; not traced */
    u8 unknown2c[0x4];
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
    AtomicRef0045c470<Object016b9108> held38; /* +0x38 */
    Array01343a80<Record013a9af0> records;    /* +0x40: its lock made free at 0xc32d66 */
    FileBuffer00d45610 fontFile;              /* +0x58 */
    float fontHeight; /* +0x170: a line's height in pixels before the scale (FUN_00e71790) */
    u8 unknown174[0x24];
    Font00e71790 *font;                            /* +0x198: in the font's file */
    AtomicRef0045c470<Object00d6eeb0> fontTexture; /* +0x1a0 */

    void setTexture(Object016b9108 *texture); /* derived name */
    void drawText(float x, float y, float scaleX, float scaleY, unsigned colour,
                  const char *text); /* derived name */
};

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */

void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

/* derived name: a layer appended for one texture, with no name and two
 * zero vectors (the temporaries of FUN_00e71790 lie above its colour: 0xe718ed
 * to 0xe718f9 against 0xe71873) */
inline void Gui00c67ff0::setTexture(Object016b9108 *texture)
{
    FUN_00c67c10(this, Name(), texture, texture, Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f));
}

/* derived name: a text drawn with the font (FUN_00e71790, "GUI_DrawText"):
 * a layer for the font's texture, then each character from the space up
 * as a rectangle of that texture (the glyph's corners in pixels over the
 * texture's size); a tab moves right by two line heights and a line feed
 * starts the next line at the first x */
inline void Gui00c67ff0::drawText(float x, float y, float scaleX, float scaleY, unsigned colour,
                                  const char *text)
{
    setTexture(fontTexture.get());
    const float width = fontTexture.get()->pixelWidth();
    const float height = fontTexture.get()->pixelHeight();
    if (!text)
        return;
    const unsigned length = strlen(text);
    if (!length)
        return;
    const float pixelU = 1.0f / width;
    const float pixelV = 1.0f / height;
    float left = x;
    for (int i = 0; i < length && text[i]; ++i) {
        const int c = text[i];
        if (c == '\n') {
            y += scaleY * fontHeight;
            left = x;
        } else if (c == '\t') {
            left += fontHeight * 2.0f;
        } else if (c >= ' ') {
            const Glyph00e71790 &glyph = font->glyphs[c - ' '];
            const float offset = glyph.offset;
            const float advance = glyph.advance;
            left += (advance + offset) * scaleX;
            FUN_00c67ff0(this, colour, left, y, glyph.width * scaleX, scaleY * fontHeight,
                         glyph.left * pixelU, glyph.top * pixelV, glyph.right * pixelU,
                         glyph.bottom * pixelV);
        }
    }
}

#endif
