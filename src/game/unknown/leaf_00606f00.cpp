/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_types.h"

/* derived names: the camera of the world (its pointer at +0x2c8), read as
 * far as this function does: a matrix to the view at +0xb0 and a matrix to
 * the clip space at +0x280, each a point's row vector times it. */
struct Camera00606f00 { /* derived name */
    u8 unknown0[0xb0];
    Matrix01343890 view; /* +0xb0 */
    u8 unknownf0[0x190];
    Matrix01343890 projection; /* +0x280 */
};

struct World00606f00 { /* derived name */
    u8 unknown0[0x2c8];
    Camera00606f00 *camera; /* +0x2c8 */
};

/* derived name: the screen's rectangle, at +0x44 of the object the record
 * holds at +0x118 */
struct Screen00606f00 { /* derived name */
    u8 unknown0[0x44];
    int left;   /* +0x44 */
    int top;    /* +0x48 */
    u32 width;  /* +0x4c */
    u32 height; /* +0x50 */
};

struct Record00606f00 { /* derived name */
    u8 unknown0[0x108];
    World00606f00 *world; /* +0x108 */
    u8 unknown110[8];
    Screen00606f00 *screen; /* +0x118 */
};

extern Record00606f00 *D_5938c40;

/* derived name: a point of the world on the screen: its clip coordinates
 * divided by w, x from (-1, 1) to (0, 1) widths and y from (1, -1) to
 * (0, 1) heights, the rectangle's corner added unless
 * `local` is set; the result says whether the point's depth in the view,
 * divided by its w there, is negative. */
// NONMATCHING: 54/70, 388 bytes for 388 (four compiles): the instructions are the base's, the
// order of six is not. The base adds the y sum's first pair before the x sum's (0x606f92), loads
// the 0.5 after the y sum's second add and converts the width after the two products with
// 0.5 / w (0x606fc3); the build adds x first and converts before them. `0.5f / w` written as the
// inverse moved the products ahead of the conversion but took a seventh register (49/70).
// Lead: the stage 2 IR's order of the two sums (the point times the matrix as an inline
// function returning the four lanes, y's sum built before x's).
int FUN_00606f00(int *x, int *y, const Float4 *point, int local) /* derived name */
{
    const Camera00606f00 *camera = D_5938c40->world->camera;
    const Screen00606f00 *screen = D_5938c40->screen;
    const Matrix01343890 &projection = camera->projection;
    const float inverse =
        1.0f / (point->x * projection.rows[0].w + point->y * projection.rows[1].w +
                point->z * projection.rows[2].w + projection.rows[3].w);
    const float clipX = (point->x * projection.rows[0].x + point->y * projection.rows[1].x +
                         point->z * projection.rows[2].x + projection.rows[3].x) *
                        inverse;
    const float clipY = (point->x * projection.rows[0].y + point->y * projection.rows[1].y +
                         point->z * projection.rows[2].y + projection.rows[3].y) *
                        inverse;
    *x = int(float(screen->width) * (clipX * 0.5f + 0.5f));
    *y = int((0.5f - clipY * 0.5f) * float(screen->height));
    if (!local) {
        *x += screen->left;
        *y += screen->top;
    }
    const Matrix01343890 &view = camera->view;
    const float viewInverse = 1.0f / (point->x * view.rows[0].w + point->y * view.rows[1].w +
                                      point->z * view.rows[2].w + view.rows[3].w);
    const float depth = (point->x * view.rows[0].z + point->y * view.rows[1].z +
                         point->z * view.rows[2].z + view.rows[3].z) *
                        viewInverse;
    return depth < 0.0f;
}
