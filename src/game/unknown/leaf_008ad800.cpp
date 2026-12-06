/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the screen's size in pixels at +0x40 (leaf_008a9930.cpp's) */
struct Screen05938c40 { /* derived name */
    u8 unknown0[0x40];
    unsigned width;  /* +0x40 */
    unsigned height; /* +0x44 */
};

/* derived names: what draws the GUI (leaf_008a9930.cpp's): the lists of one
 * frame from +0x78, the current one chosen by the index at +0x90, the
 * screen at +0xe8 */
class Gui00c67ff0; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x78];
    Gui00c67ff0 *guis[3]; /* +0x78; its extent not traced */
    unsigned currentGui;  /* +0x90 */
    u8 unknown94[0x54];
    Screen05938c40 *screen; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5989e80; /* derived name: the nodes' type */
extern const char D_15b6d9e[15];

void FUN_00c67c10(Gui00c67ff0 *gui, const Name &name, Object016b9108 *first, Object016b9108 *second,
                  const Float4A &third, const Float4A &fourth); /* derived name */
void FUN_00c67ff0(Gui00c67ff0 *gui, unsigned colour, float x, float y, float width, float height,
                  float u0, float v0, float u1, float v1); /* derived name */

/* derived name: the node named "_white_texture" added to the current list,
 * then a light grey line one pixel high drawn with it, 900 pixels long from
 * (116, 242) of a 1920 by 1080 screen */
// NONMATCHING: 44/125 in a mini with func_00503fb0.cpp (kindOf inlined) and
// leaf_00c67c10.cpp (the empty name's release gone), 502 bytes for 492: the
// base keeps the screen's sizes zero-extended to 64 bits on the frame (`mov
// qword [rbp-0x68], rcx`: CodeGenPrepare's ext moved to its load, so the IR
// had a zext; a size_t local folds back to the 32-bit conversion); the
// kindOf walk's result set in the loop in the base (`mov rbx, r12` before
// each compare); the mini's thread-local flag a call where the module has it
// initial-exec. Single-unit 42/127.
void FUN_008ad800()
{
    const unsigned width = D_5938c40->screen->width;
    const unsigned height = D_5938c40->screen->height;
    Object016b9108 *texture = findNamed<Object016b9108>(Name(D_15b6d9e), D_5989e80);
    if (!texture)
        return;
    const float scaleY = height / 1080.0f;
    const float scaleX = width / 1920.0f;
    FUN_00c67c10(D_5938c40->guis[D_5938c40->currentGui], Name(), texture, texture,
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f), Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    FUN_00c67ff0(D_5938c40->guis[D_5938c40->currentGui], 0xffe0e0e0, 116.0f * scaleX,
                 242.0f * scaleY, 900.0f * scaleX, scaleY, 0.0f, 0.0f, 0.0f, 0.0f);
}
