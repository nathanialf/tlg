/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: the width and the height of one cell of a sheet of 16 by
 * 16 cells, in texture units: set by the static initializer FUN_00b66e00
 * (0xb66fac: D_5835490 times a constant; 0xb66fb4: 1/16) and read by the
 * frame functions of 0xa5fe00 and 0xb62600 */
extern float D_5835324;
extern float D_5835328;

/* derived names: an animated cell of a sheet, made by FUN_00b65880 (the
 * cell's corners at +0xb8 to +0xc4 from its row, nothing playing, -1 at
 * +0xcc); the classes it derives from (FUN_0139c660) are not traced */
struct Sprite00b659c0 {        /* derived name */
    void advance(float delta); /* derived name */

    /* the corners of the cell, numbered along the rows of 16 */
    void showCell(int cell) /* derived name */
    {
        left = (cell % 16) * D_5835324;
        right = left + D_5835324;
        top = (cell / 16) * D_5835328;
        bottom = top + D_5835328;
    }

    u8 unknown0[0xb8];
    float left;   /* +0xb8 */
    float top;    /* +0xbc */
    float right;  /* +0xc0 */
    float bottom; /* +0xc4 */
    bool playing; /* +0xc8 */
    bool looping; /* +0xc9 */
    u8 unknownca[0x2];
    int unknowncc; /* +0xcc: -1 once the animation ends */
    float rate;    /* +0xd0 */
    float timer;   /* +0xd4: the time left of the frame shown */
    int frame;     /* +0xd8 */
    u8 firstCell;  /* +0xdc: the cell of frame 0, its row in the high nibble */
    u8 frameCount; /* +0xdd */
};

/* derived name: the animation run on by `delta` times its rate: when the
 * frame's time is out, the next frame's cell (back to the first when
 * looping, else the animation stopped) and a fifteenth of a second more */
void Sprite00b659c0::advance(float delta)
{
    if (playing) {
        timer -= delta * rate;
        if (timer < 0.0f) {
            ++frame;
            if (frame < frameCount) {
                showCell(firstCell + frame);
                timer += 1.0f / 15.0f;
            } else if (looping) {
                frame = 0;
                showCell(firstCell);
                timer += 1.0f / 15.0f;
            } else {
                unknowncc = -1;
                frameCount = 0;
                playing = false;
            }
        }
    }
}
