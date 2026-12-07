/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016cf9f8.h"

/* derived names: one step of the bodies three simulations move, each in
 * four copies of one template by a kind (the parameter does not change the
 * code): Object016cf9f8::step, FUN_00b420f0, FUN_00b42220, FUN_00b42350,
 * FUN_00b42480 (bodies of one point, called by simulate through the
 * four-case jump table at 0x13999d3 by the kind at +0x94 of the object),
 * FUN_00b419b0 to FUN_00b41f20 (two points, the table at 0x13985f3) and
 * Object016cfb98::step, FUN_00b425b0 to FUN_00b42c10 (two points and a
 * third velocity, the table at 0x139a093). Each body named by the lists of
 * the records (the list the records' current variant does not name) has the
 * velocity of each point damped by that point's damping raised to `steps`,
 * then the point moves by its velocity plus its acceleration scaled by the
 * body's own parameter, times `dt`. */

/* the velocity damped, then the point moved by it and the acceleration
 * scaled by the body's parameter (read after the velocity is stored) */
static inline void movePoint(float &x, float &y, float &vx, float &vy, float decay,
                             float accelerationX, float accelerationY,
                             const Entry0137c090 &parameters, float dt) /* derived name */
{
    float newVx = vx * decay;
    vx = newVx;
    float newVy = vy * decay;
    vy = newVy;
    float scale = parameters.accelerationScale;
    float dx = (newVx + accelerationX * scale) * dt;
    float dy = (newVy + accelerationY * scale) * dt;
    x += dx;
    y += dy;
}

template <int Kind> void Object016cf9f8::step(float dt, float steps)
{
    Entry016cf9f8 *bodies = table->source;
    if (!bodies)
        return;
    const Entry0137c090 *parameters = records->table->source;
    float decay = powf(damping, steps);
    unsigned count = records->records.size();
    if (count == 0)
        return;
    float accelerationX = acceleration * second.centre.x;
    float accelerationY = acceleration * second.centre.y;
    for (unsigned i = 0; i < count; ++i) {
        const Array05943280<unsigned> &list = records->records.at(i).list(records->variant ^ 1);
        unsigned n = list.size();
        const unsigned *ids = list.begin();
        for (unsigned j = 0; j < n; ++j) {
            unsigned id = ids[j];
            Entry016cf9f8 &body = bodies[id];
            movePoint(body.unknownc, body.unknown10, body.unknown14, body.unknown18, decay,
                      accelerationX, accelerationY, parameters[id], dt);
        }
    }
}

template void Object016cf9f8::step<0>(float dt, float steps);
template void Object016cf9f8::step<1>(float dt, float steps);
template void Object016cf9f8::step<2>(float dt, float steps);
template void Object016cf9f8::step<3>(float dt, float steps);

/* a point of a body: its position and its velocity */
struct Point00b420f0 { /* derived name */
    float x;           /* +0x0 */
    float y;           /* +0x4 */
    float vx;          /* +0x8 */
    float vy;          /* +0xc */
};

struct Body00b419b0 { /* derived name */
    u8 unknown0[0xc];
    Point00b420f0 points[2]; /* +0xc, +0x1c */
};

template <class Body> struct BodyArray00b420f0 { /* derived name */
    u8 unknown0[0x10];
    Body *bodies; /* +0x10 */
};

/* the same over bodies of two points, each with its damping and gravity */
template <int Kind> class Simulation00b419b0 /* derived name */
{
  public:
    void step(float dt, float steps);

  private:
    u8 unknown0[0x20];
    Records016cf9f8 *group; /* +0x20 */
    u8 unknown28[8];
    BodyArray00b420f0<Body00b419b0> *bodies; /* +0x30 */
    u8 unknown38[0x8c];
    float gravityX; /* +0xc4 */
    float gravityY; /* +0xc8 */
    u8 unknowncc[0x10];
    float damping;         /* +0xdc */
    float gravityStrength; /* +0xe0 */
    u8 unknowne4[0x14];
    float gravity2X; /* +0xf8 */
    float gravity2Y; /* +0xfc */
    u8 unknown100[0x10];
    float damping2;         /* +0x110 */
    float gravity2Strength; /* +0x114 */
};

template <int Kind> void Simulation00b419b0<Kind>::step(float dt, float steps)
{
    Body00b419b0 *bodies = this->bodies->bodies;
    if (!bodies)
        return;
    const Entry0137c090 *parameters = group->table->source;
    float decay = powf(damping, steps);
    float decay2 = powf(damping2, steps);
    u32 cellCount = group->records.size();
    if (cellCount == 0)
        return;
    float gravityX = gravityStrength * this->gravityX;
    float gravityY = gravityStrength * this->gravityY;
    float gravity2X = gravity2Strength * this->gravity2X;
    float gravity2Y = gravity2Strength * this->gravity2Y;
    for (u32 i = 0; i < cellCount; ++i) {
        const Array05943280<unsigned> &list = group->records.at(i).list(group->variant ^ 1);
        u32 count = list.size();
        const u32 *ids = list.begin();
        for (u32 j = 0; j < count; ++j) {
            u32 id = ids[j];
            Body00b419b0 &body = bodies[id];
            Point00b420f0 &first = body.points[0];
            Point00b420f0 &second = body.points[1];
            movePoint(first.x, first.y, first.vx, first.vy, decay, gravityX, gravityY,
                      parameters[id], dt);
            movePoint(second.x, second.y, second.vx, second.vy, decay2, gravity2X, gravity2Y,
                      parameters[id], dt);
        }
    }
}

template class Simulation00b419b0<0>;
template class Simulation00b419b0<1>;
template class Simulation00b419b0<2>;
template class Simulation00b419b0<3>;

/* the same over bodies of two points and a third velocity, damped alone */
template <int Kind> void Object016cfb98::step(float dt, float steps)
{
    Entry016cfb98 *bodies = table->source;
    if (!bodies)
        return;
    const Entry0137c090 *parameters = records->table->source;
    float decay = powf(damping, steps);
    float decay2 = powf(damping2, steps);
    float accelerationX = acceleration * second.centre.x;
    float accelerationY = acceleration * second.centre.y;
    float acceleration2X = acceleration2 * fourth.centre.x;
    float acceleration2Y = acceleration2 * fourth.centre.y;
    float decay3 = powf(damping3, steps);
    unsigned count = records->records.size();
    for (unsigned i = 0; i < count; ++i) {
        const Array05943280<unsigned> &list = records->records.at(i).list(records->variant ^ 1);
        unsigned n = list.size();
        const unsigned *ids = list.begin();
        for (unsigned j = 0; j < n; ++j) {
            unsigned id = ids[j];
            Entry016cfb98 &body = bodies[id];
            movePoint(body.unknownc, body.unknown10, body.unknown14, body.unknown18, decay,
                      accelerationX, accelerationY, parameters[id], dt);
            movePoint(body.unknown1c, body.unknown20, body.unknown24, body.unknown28, decay2,
                      acceleration2X, acceleration2Y, parameters[id], dt);
            body.unknown3c *= decay3;
            body.unknown40 *= decay3;
        }
    }
}

template void Object016cfb98::step<0>(float dt, float steps);
template void Object016cfb98::step<1>(float dt, float steps);
template void Object016cfb98::step<2>(float dt, float steps);
template void Object016cfb98::step<3>(float dt, float steps);
