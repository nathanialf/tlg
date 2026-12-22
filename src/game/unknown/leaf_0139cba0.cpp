/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_node0139c910.h"

/* derived names: the frames a second the shake's step is counted in, and the
 * farthest a loose socket strays, both times the node's scale */
static const float SHAKE_RATE = 30.0f;
static const float SHAKE_LIMIT = 36.0f;

/* derived name: a point placed by the rows of a placement */
static inline Point0139c660 place(const Point0139c660 &point,
                                  const Matrix0139c660 &placement) /* derived name */
{
    return Point0139c660(
        point.x * placement.m[0][0] + point.y * placement.m[1][0] + placement.m[2][0],
        point.x * placement.m[0][1] + point.y * placement.m[1][1] + placement.m[2][1]);
}

/* derived name: the bounds by reference, the value's own address handed back
 * when it is inside them (0x139cd91..0x139cdcb) */
static inline const float &clamp(const float &value, const float &low,
                                 const float &high) /* derived name */
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: a socket placed at its point of the node's shape, then moved
 * from it: while it parts (state 4) it swings along the way it left, the
 * swing dying out over a second, and once loose (state 1) it wanders at
 * random inside the limit */
void FUN_0139cba0(Node0139c910 *node, const Point0139c660 *points, int index,
                  const Matrix0139c660 *placement, float elapsed) /* derived name */
{
    Socket0139c910 &socket = node->sockets[index];
    socket.placed = place(points[index], *placement);
    switch (socket.state) {
    case 1: {
        const float step = elapsed * SHAKE_RATE * node->scale;
        const float limit = node->scale * SHAKE_LIMIT;
        socket.current.x += step + -2.0f * step * (rand() / (float)RAND_MAX);
        socket.current.y += step + -2.0f * step * (rand() / (float)RAND_MAX);
        socket.current.x = clamp(socket.current.x, -limit, limit);
        socket.current.y = clamp(socket.current.y, -limit, limit);
        break;
    }
    case 4:
        socket.unknown20 -= elapsed;
        if (socket.unknown20 > 0.0f) {
            socket.unknown24 -= elapsed;
            if (socket.unknown24 > 0.0f) {
                const float swing = cosf(socket.unknown24 * 12.566371f) * socket.unknown24;
                socket.current =
                    Point0139c660(swing * socket.previous.x, swing * socket.previous.y);
            }
        } else {
            socket.state = 1;
        }
        break;
    }
    socket.position =
        Point0139c660(socket.placed.x + socket.current.x, socket.placed.y + socket.current.y);
}
