/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ease01401530.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: two tables of angles in degrees, filled by FUN_001bd010
 * (257 entries each, 0x1bd080 to 0x1bd12b): the angle whose tangent is
 * i / 256, and the one whose tangent is the square root of i / 256 */
extern float D_16dd440[257]; /* derived name */
extern float D_16dd850[257]; /* derived name */

/* derived name: an angle of the first eighth of the circle taken to the
 * quarter its tangent's two parts lie in, by their sign bits: the quarter's
 * part made first (the difference takes the 1.0's register while x's sign is
 * still held in xmm5, 0x1382811), y's sign after the last use of x's (it
 * takes the same xmm5, 0x1382822) */
static inline float quarterAngle(float angle, float y, float x) /* derived name */
{
    const float signX = copySign01401530(1.0f, x);
    return ((1.0f - signX) * 90.0f + angle * signX) * copySign01401530(1.0f, y);
}

/* derived name: the angle of (x, y) in degrees, -180 to 180, from the table
 * of tangents; 0 where both parts are under 1e-5 */
static inline float angleOf(float y, float x) /* derived name */
{
    const float ax = fabsf(x);
    const float ay = fabsf(y);
    float angle;
    if (ax > ay) {
        if (!(ax >= 1e-5f))
            return 0.0f;
        angle = D_16dd440[static_cast<int>(ay * 256.0f / ax)];
    } else {
        if (!(ay >= 1e-5f))
            return 0.0f;
        angle = 90.0f - D_16dd440[static_cast<int>(ax * 256.0f / ay)];
    }
    return quarterAngle(angle, y, x);
}

/* derived name: the same angle from the squares of the two parts, each with
 * its part's sign, one of them not 0 */
static inline float angleOfSquares(float y, float x) /* derived name */
{
    const float ax = fabsf(x);
    const float ay = fabsf(y);
    float angle;
    if (ax > ay)
        angle = D_16dd850[static_cast<int>(ay * 256.0f / ax)];
    else
        angle = 90.0f - D_16dd850[static_cast<int>(ax * 256.0f / ay)];
    return quarterAngle(angle, y, x);
}

/* derived name: the cell an angle falls in, the cells laid from half the
 * span below 0; -1 outside them */
static inline int cellOf(float angle, float span, float cellsPerDegree,
                         int cells) /* derived name */
{
    const float along = angle + span * 0.5f;
    if (along >= 0.0f) {
        const int cell = static_cast<int>(along * cellsPerDegree);
        return cell < cells ? cell : -1;
    }
    return -1;
}

/* derived names: the column and the row of the grid of angles a direction
 * falls in (its heading about y, then its height), each -1 outside the
 * grid; 1 when it has both. A direction along y has neither. Called by
 * FUN_0098ebf0 with the three corners of a triangle (0x98fb50). */
int FUN_01382740(int *column, int *row, int columns, int rows, const Float4A &direction,
                 float columnSpan, float columnsPerDegree, float rowSpan,
                 float rowsPerDegree) /* derived name */
{
    const float flat = direction.x * direction.x + direction.z * direction.z;
    if (!(flat >= 1e-5f)) {
        *row = -1;
        *column = -1;
        return 0;
    }
    const int atColumn =
        cellOf(angleOf(direction.x, direction.z), columnSpan, columnsPerDegree, columns);
    *column = atColumn;
    const float y = direction.y;
    const float height = y * y * (!(y < 0.0f) ? 1.0f : -1.0f);
    const int atRow = cellOf(angleOfSquares(height, flat), rowSpan, rowsPerDegree, rows);
    *row = atRow;
    return atColumn >= 0 && atRow >= 0;
}
