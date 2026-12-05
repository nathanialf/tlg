/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the limits FUN_0096ef60 applies, at +0xb4 to +0xcc of the
 * object FUN_01380980 passes first */
struct Limits0096ef60 { /* derived name */
    u8 unknown0[0xb4];
    float wearSpeed; /* +0xb4: the speed above which the wear grows */
    float wearRate;  /* +0xb8 */
    float wearMost;  /* +0xbc: the most wear a step adds, before the scale */
    float heatSpeed; /* +0xc0: the speed above which the heat grows */
    float heatRate;  /* +0xc4 */
    float heatStep;  /* +0xc8: the most heat a step adds */
    float heatMost;  /* +0xcc */
};

/* derived names: the moving body FUN_0096ef60 steps: its position at
 * +0x10, velocity at +0x2f0 and the speed at +0x2fc */
struct Body0096ef60 { /* derived name */
    u8 unknown0[0x4];
    float wearScale; /* +0x4 */
    u8 unknown8[0x8];
    float x, y, z; /* +0x10 */
    u8 unknown1c[0x6c];
    float wear; /* +0x88 */
    u8 unknown8c[0x254];
    float heat;     /* +0x2e0 */
    float push;     /* +0x2e4: the acceleration per unit of force */
    float topSpeed; /* +0x2e8: in frames: the speed 60 / topSpeed is the most the push reaches */
    u8 unknown2ec[0x4];
    float vx, vy, vz; /* +0x2f0 */
    float speed;      /* +0x2fc */
    u8 unknown300[0x24];
    float heatScale; /* +0x324 */
};

/* derived name: a step of `delta` seconds of the body pushed by the force
 * (fx, fy, fz): the push fading out toward the top speed, the velocity and
 * the position moved on, the speed kept, and the wear and the heat raised by
 * the speed over their limits */
// NONMATCHING: 15/65 single-file, 361 bytes against 365 (round 674B): the operations and their order are the base's;
// the registers differ: the base materialises zero again after the push's block (`vxorps xmm3` before the speed's
// zero test) and gives the push xmm4, the build keeps the entry's zero live throughout (MachineCSE across the edge)
void FUN_0096ef60(const Limits0096ef60 *limits, Body0096ef60 *body, float delta, float fx, float fy,
                  float fz) /* derived name */
{
    float push = body->push;
    if (body->topSpeed > 0.0f) {
        const float top = 60.0f / body->topSpeed;
        const float room = top - body->speed;
        push *= (room < 0.0f ? 0.0f : room) / top;
    }
    const float step = push * delta;
    const float vx = body->vx + step * fx;
    const float vy = body->vy + step * fy;
    const float vz = body->vz + step * fz;
    body->vx = vx;
    body->vy = vy;
    body->vz = vz;
    const float x = body->x + vx * delta;
    const float y = body->y + vy * delta;
    const float z = body->z + vz * delta;
    body->x = x;
    body->y = y;
    body->z = z;
    const float speed = sqrtf(vx * vx + vy * vy + vz * vz);
    body->speed = speed;
    const float over = speed - limits->wearSpeed;
    const float wear = (over > 0.0f ? over : 0.0f) * limits->wearRate;
    body->wear += (wear < limits->wearMost ? wear : limits->wearMost) * body->wearScale;
    const float hot = speed - limits->heatSpeed;
    if (hot > 0.0f) {
        const float heat = delta * 30.0f * hot * limits->heatRate * body->heatScale;
        const float raised = (heat < limits->heatStep ? heat : limits->heatStep) + body->heat;
        body->heat = raised < limits->heatMost ? raised : limits->heatMost;
    }
}
