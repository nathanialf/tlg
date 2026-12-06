/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: what a part's owner points at (+0x10) and the rate read
 * from it (+0x14) */
struct Body012dda00 { /* derived name */
    char unknown00[0x14];
    float rate; /* +0x14 */
};

struct Owner012dda00 { /* derived name */
    char unknown00[0x10];
    Body012dda00 *body; /* +0x10 */
};

/* derived names: one of the three parts of the object (0x2d0 bytes) */
struct Part012dda00 { /* derived name */

    int isBusy() const /* derived name */
    {
        if (state == 1) {
            return 1;
        }
        if (mode == 0) {
            return 0;
        }
        if (mode == 1) {
            return 1;
        }
        return owner->body->rate * 3.0f + progress > 0.95f;
    }

    Owner012dda00 *owner; /* +0x0 */
    char unknown08[0xdc];
    int state; /* +0xe4 */
    char unknownE8[0x28];
    int mode; /* +0x110 */
    char unknown114[0x5c];
    float progress; /* +0x170 */
    char unknown174[0x15c];
};

struct Object012dda00 { /* derived name */

    float distance() const /* derived name */
    {
        const float x = toX - fromX;
        const float y = toY - fromY;
        const float z = toZ - fromZ;
        return sqrtf(x * x + y * y + z * z);
    }

    char unknown00[0x10];
    Part012dda00 parts[3]; /* +0x10 */
    char unknown880[0x10];
    float fromX; /* +0x890 */
    float fromY; /* +0x894 */
    float fromZ; /* +0x898 */
    char unknown89C[0x24];
    int unknown8C0; /* +0x8c0 */
    int unknown8C4; /* +0x8c4 */
    char unknown8C8[0x8];
    float toX; /* +0x8d0 */
    float toY; /* +0x8d4 */
    float toZ; /* +0x8d8 */
    char unknown8DC[0x24];
    float unknown900; /* +0x900 */
};

/* derived name: 1 while a part is busy; otherwise, with both words at
 * +0x8c0 clear, 1 while the value at +0x900 is under 0.2 or the two points
 * are closer than 1.25. */
int FUN_012dda00(Object012dda00 *self) /* derived name */
{
    int result = 0;
    if (self->parts[0].isBusy() || self->parts[1].isBusy() || self->parts[2].isBusy() ||
        (self->unknown8C4 == 0 && self->unknown8C0 == 0 &&
         (self->unknown900 < 0.2f || self->distance() < 1.25f))) {
        result = 1;
    }
    return result;
}
