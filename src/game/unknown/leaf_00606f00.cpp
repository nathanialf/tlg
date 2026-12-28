/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_projection00606f00.h"

/* derived name: a point of the world on the screen: its clip coordinates
 * divided by w, x from (-1, 1) to (0, 1) widths and y from (1, -1) to
 * (0, 1) heights, the rectangle's corner added unless
 * `local` is set; the result says whether the point's depth in the view,
 * divided by its w there, is negative. */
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
    const float across = clipX * 0.5f + 0.5f;
    const float up = clipY * 0.5f + 0.5f;
    *x = int(across * float(screen->width));
    *y = int((1.0f - up) * float(screen->height));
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
