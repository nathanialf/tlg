/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sprite00b659c0.h"

/* derived name: the animation run on by `delta` times its rate: when the
 * frame's time is out, the next frame's cell (back to the first when
 * looping, else the animation stopped) and a fifteenth of a second more */
void Sprite00b659c0::advance(float delta)
{
    if (playing) {
        timer -= delta * rate;
        if (timer < 0.0f) {
            ++frame;
            if (frame < animation.frameCount) {
                showCell(animation.firstCell + frame);
                timer += 1.0f / 15.0f;
            } else if (looping) {
                frame = 0;
                showCell(animation.firstCell);
                timer += 1.0f / 15.0f;
            } else {
                unknowncc = -1;
                animation.frameCount = 0;
                playing = false;
            }
        }
    }
}

/* derived name: the sprite set up as a row's first cell, nothing playing
 * (FUN_00b62340 calls it on the sprites made); the corners set left, top, right, bottom
 * (0xb6594f to 0xb65986), not in showCell's order */
void Sprite00b659c0::setup(int row)
{
    id = row;
    changed = ~0u;
    position = Point0139c660::zero();
    angle = 0.0f;
    scale = 1.0f;
    matrix = Matrix0139c660::identity();
    FUN_0139c660();
    left = 0.0f;
    top = row * D_5835328;
    right = left + D_5835324;
    bottom = top + D_5835328;
    playing = false;
    unknowncc = -1;
}
