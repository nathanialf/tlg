/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axisangle.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_float4_operators.h"
#include "tlg_game_projection00606f00.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_libc.h"

/* derived names: the formatted text drawn beside a point of the world, away
 * from the middle of the screen: the way from the middle to the point on the
 * screen as an angle, the camera's up turned by it about the camera's own
 * depth axis, the text put 0.75 along it and aligned by the quarter the angle
 * lies in. Four parameters are not read */
// NONMATCHING: 672 bytes for 678, 70/149 instructions (linked mini, round 2920D). Left: the alignment's
// three compares, ahead of the second FUN_00606f00 in the base (0x204d79 to 0x204da7), behind it
// here, and the registers of the up's lanes.
void FUN_00204b50(int unknown0, const Float4 &point, int unknown2, const TextStyle00205810 &style,
                  int unknown4, const char *format, float unknown6, ...) /* derived name */
{
    va_list args;
    va_start(args, unknown6);
    const Screen00606f00 *screen = D_5938c40->screen;
    const Matrix01343890 &view = D_5938c40->world->camera->view;
    const float axisX = view.rows[0].z;
    const float axisY = view.rows[1].z;
    const float axisZ = view.rows[2].z;
    int x;
    int y;
    FUN_00606f00(&x, &y, &point, 0);
    const float down = y - screen->top - screen->height * 0.5f;
    const float across = x - screen->left - screen->width * 0.5f;
    const float angle = atan2f(across, down) * 57.295776f;
    const Object00206a90 rotation(axisX, axisY, axisZ, angle);
    const Float4 place = point - Float4(upOf(rotation.rotation)) * 0.75f;
    const int align = angle > 0.0f ? (angle >= 90.0f ? 9 : 8) : (angle <= -90.0f ? 11 : 10);
    drawTextAt(place, style, align, format, args);
    va_end(args);
}
